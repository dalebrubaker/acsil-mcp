# acsil-mcp — Implementation Plan

Status: CP0 done (CI green 2026-09-28). CP1 live in Sierra Chart 2883 (2026-11-25); three live checks
remain. CP2 done and checked live (2026-11-25), except study inputs (deferred). CP3 done and checked live
(2026-11-25). CP4 `move_chart_to_time` checked live, `install.md`, `tools.md`,
packaging, and `release.yml` done (2026-11-25); the v0.1.0 tag remains.

## Objective

An open-source [Model Context Protocol](https://modelcontextprotocol.io) server that lets an AI
assistant (Claude Code, Claude Desktop, Codex, Cursor, ...) read and navigate the charts that are
**open in Sierra Chart right now**: list charts, see the bars that are on screen, read study values,
read fills, take a snapshot, and scroll a chart to a date. It can never trade.

What distinguishes it from existing Sierra Chart MCP projects (file-exporter and configuration
bridges): it answers live requests from inside the running charts, and it knows what the user is
looking at — visible range, cursor bar, and scroll position.

Sierra Chart is a trademark of its owner; this project is not affiliated with or endorsed by it.

## Architecture

```text
MCP client ──stdio──► acsil-mcp server (.NET 10, ModelContextProtocol SDK)
                          │  loopback TCP 127.0.0.1:22921, length-prefixed JSON
                          ▼
AcsilMcp.dll (loaded once by Sierra Chart)
  process-global agent registry + socket thread
     ▲ enqueue request for chart K, wait with timeout
     │
  "ACSIL MCP Chart Agent" study — one per exposed chart, in any chartbook
     runs on the SC thread each update (UpdateAlways = 1), drains its queue,
     reads its own chart, fulfils the reply
```

Decisions:

1. **Per-chart agent study, opt-in.** The user adds the agent study to each chart to expose. It is
   required: the visible range, cursor, fills, and `ScrollToDateTime` are members of the *calling*
   study's `sc`, valid only for its own chart (see Verified ACSIL Surface). Opt-in is also the
   privacy boundary — charts without an agent are invisible to the assistant.
2. **Process-global registry spans chartbooks.** `GetHighestChartNumberUsedInChartBook` covers only
   the caller's chartbook, but a study DLL is loaded once per Sierra Chart process, so its statics
   are shared by all chartbooks. Chart identity is `chartbook + chart number`; the display name is
   `"<chartbook> #<n> <symbol> <period>"`. The first agent to register starts the socket thread;
   the last to unregister stops it.
3. **Thin C++, shaping in C#.** C++ returns raw index-range data, hard-capped per request. The
   server does downsampling (LTTB), defaults such as `visibleOnly`, null rules, PNG resizing, and
   all tool descriptions, so tool changes never require reloading the DLL into Sierra Chart.
4. **Loopback TCP with length-prefixed JSON, no messaging library.** Winsock on the C++ side and
   `TcpClient` on the .NET side. No libzmq to ship, and it works under Wine. Bind `127.0.0.1` only;
   port is a study input (default 22921).
5. **Core/adapter split in C++.** `core/` (registry, framing, JSON, request validation) never
   includes `sierrachart.h` and is unit-tested in CI. `adapter/` holds the ACSIL study and is the
   only code that touches `sc`.
6. **ACSIL headers live in `native/ACS_Source`.** Sierra Chart's `.h` files are committed there
   so CI can build the DLL. `AcsSourceDir` (default `native\ACS_Source`) points the build at another folder,
   such as an installation's `ACS_Source`. CI builds the DLL only when `sierrachart.h` is present.
7. **Build and deploy on every build.** `AcsilMcp.sln` holds the DLL, its Catch2 tests,
   `ScUdpCommand`, and the .NET projects. Before a build, each Sierra Chart instance listed in the
   git-ignored `native\AcsilMcp.user.props` is sent `RELEASE_ALL_DLLS` over UDP. After it, the DLL
   and PDB are copied to `<instance>\Data` and `ALLOW_LOAD_ALL_DLLS` is sent.
   `-p:SkipSierraChartDeploy=true` disables both steps.
8. **Distribution.** GitHub Releases attach `AcsilMcp.dll` and a self-contained
   `acsil-mcp.exe`. The server is also published as a `dotnet tool` (`dotnet tool install -g
   acsil-mcp`).

## Verified ACSIL Surface

Verified 2026-09-28 against `sierrachart.h` (`SC_DLL_VERSION` 2876 and 2882) and the
sierrachart.com ACSIL docs.

Headers refreshed 2026-12-14 from Sierra Chart 2991 (`SC_DLL_VERSION` 2989); every member in the
table still compiles. Two type changes in that version (new `ACSILTypes.h`): chart and study arrays
(`SCFloatArray`, `ActiveToolYValue`) hold `double` instead of `float`, and
`s_SCOrderFillData::InternalOrderID` is `uint64_t`. The adapter still narrows array values to
`float`; `internalOrderId` is carried as 64-bit. Not yet checked live in 2991.

| Need | ACSIL | Notes |
|---|---|---|
| Enumerate charts | `GetHighestChartNumberUsedInChartBook()`, `GetChartName`, `GetChartSymbol`, `ChartbookName()`, `GetChartTimeZone` | Caller's chartbook only; covered by decision 2 |
| Bars | `GetChartBaseData(chartNum, SCGraphData&)` | |
| Visible range | `IndexOfFirstVisibleBar` / `IndexOfLastVisibleBar` | Read-only, own chart; needs `UpdateAlways = 1` to track scrolling |
| Studies | `GetStudyCount`, `GetStudyIDByIndex`, `GetChartStudyShortName`, `GetStudyNameFromChart`, `GetStudySubgraphNameFromChart`, `GetStudyArraysFromChartUsingID`, `GetStudyDataStartIndexFromChartUsingID` | Any chart number in the caller's chartbook. `GetStudyIDByIndex` is one-based (0 = main price graph). `GetStudyArraysFromChartUsingID` makes the caller's chart recalculate when the referenced chart reloads; CP2 only references its own chart. Unused subgraphs have empty arrays (rechecked 2026-11-25, `SC_DLL_VERSION` 2882) |
| Study hidden | `GetStudyVisibilityState(StudyID)` | Caller's own chart; 1 visible, 0 hidden (2026-11-25, 2882) |
| Bar times | `SCDateTime::GetDateTimeYMDHMS_MS` | Milliseconds for tick and trade charts (2026-11-25, 2882) |
| Study inputs | `GetChartStudyInputType` / `Int` / `Float` / `String` | |
| Cursor bar | `ActiveToolIndex` | Only kept current when `ReceivePointerEvents` is set and the Pointer, Chart Values, or Hand tool is selected |
| Scroll | `ScrollToDateTime` (read/write `SCDateTime` member) | Own chart; applied after the study function returns, then cleared. Screen placement is undocumented; live, the bar lands at the right edge (2026-11-25, 2883) |
| Snapshot | `SaveChartImageToFileExtended(chartNum, path, w, h, includeOverlays)` | Asynchronous (after return); last call wins; nonzero `w`/`h` resizes the user's chart, so always pass 0,0; hidden charts need `includeOverlays = 0` |
| Fills / position | `GetOrderFillArraySize`, `GetOrderFillEntry`, `GetTradePosition` | Own chart's symbol and trade account only; fills load asynchronously after a reload. Docs: set `MaintainTradeStatisticsAndTradesData = 1` to keep fills maintained; `FillDateTime` is already in the chart time zone; Trade Simulation Mode decides simulated vs real (2026-11-25, 2882) |
| Cursor y value | `ActiveToolYValue` | Price-scale value at the pointer in the region it is over; updated with pointer events (2026-11-25, 2882) |
| Drawings | `GetUserDrawnChartDrawing(chartNum, type, s_UseTool&, index)` | |
| Zoom | `ChartBarSpacing` (writable) | Out of scope for v1 |
| Time to bar | `GetContainingIndexForSCDateTime`, `GetStartDateTimeForTradingDate`, `GetTradingDayDate` | Containing index clamps to 0 / last; trading dates follow the chart's Session Times, so an evening session belongs to the next date (2026-11-25, 2882) |

Semantic gap: Sierra Chart subgraphs hold `0` where nothing is computed. Report `null` only before
the study's data start index and at the still-forming last bar, and document that a `0` may mean
"no value".

Times are reported as chart-local wall-clock ISO strings plus the chart's time zone name. No UTC
conversion.

## MCP Tools (v1)

| Tool | Checkpoint | Purpose |
|---|---|---|
| `list_charts` | CP1 | Charts with an agent: identity, symbol, period, bar count, time zone |
| `get_chart_summary` | CP2/CP3 | Visible and loaded range, last price, study names, cursor bar with every study's value there |
| `get_chart_bars` | CP2 | OHLCV, `visibleOnly = true` by default, `maxBars` with LTTB beyond it |
| `get_chart_studies` | CP2 | Subgraph series (and optionally inputs) for the same range |
| `get_chart_fills` | CP3 | Fills and position for the chart's symbol and trade account |
| `get_chart_snapshot` | CP3 | PNG, resized server-side to `maxWidth` |
| `move_chart_to_time` | CP4 | The only mutation: scroll; returns the resulting visible range |
| `get_chart_drawings` | CP5 | User-drawn tools as data |

Failures return `{"error": "..."}` naming the chart and the reason (for example "agent did not
respond within 5 s — chart hidden or Sierra Chart busy").

## Safety

- The DLL calls no order, position-changing, or trade-account-changing ACSIL function, and never
  writes `SelectedTradeAccount` or auto-trading members. `docs/safety.md` states the boundary.
- CI source guard: a script fails the build if C++ sources contain any of
  `BuyEntry|SellEntry|BuyExit|SellExit|BuyOrder|SellOrder|SubmitOrder|ModifyOrder|CancelOrder|CancelAllOrders|FlattenPosition|FlattenAndCancel|SelectedTradeAccount|SendOrdersToTradeService`.
- Every mutation is a separately typed, reviewed tool; never a generic command dispatcher. v1 has
  exactly one (`move_chart_to_time`).
- No network exposure: loopback only, stdio MCP transport, no remote hosting in v1.

## Repository Layout

```text
acsil-mcp/
  AcsilMcp.sln
  README.md  AGENTS.md  CLAUDE.md  LICENSE  SECURITY.md  CONTRIBUTING.md  CHANGELOG.md
  docs/  PLAN.md  safety.md  protocol.md  (later: install.md  tools.md)
  native/
    AcsilMcp.vcxproj  AcsilMcpTests.vcxproj  vcpkg.json (catch2, nlohmann-json)
    AcsilMcp.user.props.example   per-machine deploy targets (copy to AcsilMcp.user.props)
    ACS_Source/  Sierra Chart headers
    core/        Framing, AgentRegistry, Dispatcher, SocketServer, Bridge — no sierrachart.h
    adapter/     DllName.cpp, AgentStudy.cpp (scsf_AcsilMcpChartAgent)
    triplets/    x64-windows-static-v143 (pins vcpkg to the project toolset)
    tests/       Catch2 tests for core/
  server/
    AcsilMcp.Server/        .NET 10 MCP server (stdio), assembly acsil-mcp
    AcsilMcp.Server.Tests/  xUnit; fake agent over loopback TCP
  tools/ScUdpCommand/       RELEASE_ALL_DLLS / ALLOW_LOAD_ALL_DLLS sender used by the build
  scripts/check-no-trading.ps1
  .github/workflows/  ci.yml  (CP4: release.yml)
```

## Checkpoints

Each checkpoint ends with build + tests and a live check in Sierra Chart run by the maintainer.

### CP0 — Repository bootstrap

Public GitHub repo, license, README skeleton with status and disclaimer, `.gitignore`
(VS/.NET/vcpkg), layout above with empty projects that build, `ci.yml` (windows-latest: vcpkg +
MSBuild for `core/` tests, `dotnet test`, source guard). Acceptance: CI green on `main`.

Local result (2026-09-28): Debug and Release build against the `SC_DLL_VERSION` 2882 headers.
The DLL exports `scdll_DLLName`, `scdll_DLLVersion`, and `scsf_AcsilMcpChartAgent`. Native and
server tests pass. The guard passes clean and fails on a planted `sc.BuyEntry`. A deploy dry run
to a scratch folder sent both UDP commands and copied the DLL and PDB. Remaining: commit the
headers and the skeleton, CI green on `main`, and a live check that the study appears in Sierra
Chart's Add Custom Study list. CI went green on `main` after pinning the vcpkg triplet to v143
(the runner's Visual Studio 2026 otherwise builds dependencies with v145).

### CP1 — Transport skeleton and `list_charts`

- C++: registry (per-agent queue, promise with timeout, fail-all on unregister), framing, socket
  thread lifetime tied to agent refcount, `PING` and `LIST_CHARTS`. Study inputs: port, timeout.
- Server: TCP client with reconnect, `list_charts`.
- Tests: Catch2 for registry (enqueue/fulfil/timeout/agent removed mid-request) and framing; xUnit
  against a fake agent.
- Live: agents in two chartbooks both listed; Sierra Chart unaffected when the server is absent;
  DLL release/reload stops and restarts the thread cleanly; measure latency against the chart
  update interval.

Result (2026-09-28, off-line): implemented as `core/Framing.h`, `AgentRegistry`, `Dispatcher`,
`SocketServer`, `Bridge`, the agent study, and the server's `AgentClient` and `list_charts`.
`LIST_CHARTS` and `PING` are answered on the socket thread; chart-routed requests wait for the
agent. `LIST_CHARTS` also reports `lastUpdateAgeMs` (the expected wait for a chart request) and
`pendingRequests`. Native tests (18 cases) passed 30 of 30 runs; server tests (22) pass. An
end-to-end run of the real core in a scratch host against the real MCP server over stdio listed
two chartbooks. Protocol: [protocol.md](protocol.md).
Remaining live check: the acceptance items above, run by the maintainer with a deploying build.

### CP2 — Summary, bars, studies

- C++: `GET_SUMMARY`, `GET_BARS first last`, `GET_STUDIES first last [inputs]`; cap 50,000 bars.
- Server: `get_chart_summary`, `get_chart_bars`, `get_chart_studies`; LTTB; null rules.
- Live: visible range matches the screen after scrolling; study values match the Chart Values
  window at three bars.

Result (2026-11-25, off-line): `core/ChartCommands` answers the three commands behind a
`ChartSource` interface; the adapter's `ScChartSource` reads `sc`. Protocol version 2. Native tests
(33 cases) and server tests (33) pass; the no-trading guard is clean. Changes from the plan above:

- **Downsampling merges buckets instead of LTTB.** Bars beyond `maxBars` are merged (open of the
  first, highest high, lowest low, close of the last, summed volumes); study values are taken at
  each bucket's last bar. Merging never drops a high or low and keeps bars and studies on the same
  buckets; LTTB picks different points per series.
- **Ranges** are `visibleOnly` (default), `fromIndex`/`toIndex`, or `lastBars`. Time-based ranges
  are left for CP4, which needs date lookup for `move_chart_to_time` anyway.
- **Study inputs are not in CP2.** `GetChartStudyInputType` gives no input count, so reading inputs
  needs its own check against the docs and a live chart.
- The cursor block of `get_chart_summary` stays in CP3.

Live result (2026-11-25, Sierra Chart 2883, MESZ26 1-trade chart, ~10.5 M bars): the visible range
matched the screen at the live edge and after scrolling to bar 0 (times confirmed by the
maintainer). A 10-bar Moving Average - Simple matched the SMA recomputed from `get_chart_bars` closes
at four bars, and was null before its `dataStartIndex` (9). Millisecond bar times, bar merging, and
volume detail came through as designed. Not yet seen live: hidden studies and studies with short
names.

### CP3 — Fills, snapshot, cursor

- C++: `GET_FILLS`, `GET_POSITION`, `SNAPSHOT path` (0,0); cursor via `ActiveToolIndex` with
  `ReceivePointerEvents` enabled.
- Server: `get_chart_fills`, `get_chart_snapshot` (waits for the PNG to appear and stabilise, then
  resizes), cursor block in `get_chart_summary`.
- Live: snapshot does not resize or flicker the chart; pointer events do not change mouse,
  drawing-tool, or chart-trading behaviour (if they do, drop the cursor feature); fills match the
  Trade Activity Log.

Result (2026-11-25, off-line): `docs/safety.md` lists the trade-data reads and the pointer-event and
snapshot settings first. Protocol version 3. Native tests (37 cases) and server tests (40) pass; the
no-trading guard is clean. Changes from the plan above:

- **One `GET_FILLS` command** returns fills and the position together (no separate `GET_POSITION`),
  saving a round trip through the chart's agent.
- **Cursor tracking is a study input** ("Report Cursor Bar", on by default), so it can be turned off
  if pointer events change behaviour, without dropping the feature for everyone. The cursor is
  reported only after a pointer event has arrived, since `ActiveToolIndex` starts at 0.
- **The DLL picks the snapshot path** (`%TEMP%\acsil-mcp\<chart>-<n>.png`), so no client can make
  Sierra Chart write elsewhere. Scaling uses System.Drawing (the server is Windows-only anyway).
- `scripts/run-mcp-server.cmd` runs the server from a temp copy of the Release build, so a build can
  replace `bin\Release` while an MCP client is connected.

Live result (2026-11-25, Sierra Chart 2883): the snapshot returned the 1042×544 chart scaled to
1000 px and the temp file was removed. Fills returned the flat Sim1 position (no MESZ26 fills that
day); the position's high/low during the position are ±DBL_MAX when flat, now reported as null. The
cursor did not report until `sc.ReceivePointerEvents` was set in `SetDefaults`, as Sierra Chart's
samples do; setting it only on later calls delivered no pointer events. With that, the Chart Values
tool gave the cursor bar, its OHLCV, the price at the pointer, and the MA value there.
The maintainer confirmed the cursor matched the Chart Values window, snapshots did not flicker or
resize the chart, and pointer events did not change pointer, drawing-tool, or chart-trading
behaviour. Two Sim fills (sell then buy 100 MESZ26) came back with their times, prices, order ids,
and the resulting flat position with daily P&L −1,625, which matches the fill prices. Comparing
against the Trade Activity Log was skipped: switching that log to simulated crashed Sierra Chart
2883 for the maintainer.

### CP4 — `move_chart_to_time`, docs, v0.1.0

- `docs/safety.md` entry first, then `SCROLL_TO` (sets `ScrollToDateTime`; reply sent on the
  agent's next call with the resulting visible range) and the tool.
- Live check settles where the date lands on screen; document it in the tool description.
  Date-only input resolves to the end of that day's session.
- `install.md` (DLL install, study setup, client config for Claude Code / Claude Desktop / Codex),
  `tools.md`, `release.yml`, tag `v0.1.0`.

Result (2026-11-25, off-line): the `docs/safety.md` row was finalized first. `SCROLL_TO` (protocol 4)
scrolls to a loaded bar's own time; the server's `move_chart_to_time` then reads the visible range
(GET_SUMMARY, up to ten times, 100 ms apart) until the bar is on screen. That replaces the planned
deferred reply on the agent's next call and needs no registry change. A date alone uses the chart's
Session Times (`GetStartDateTimeForTradingDate`) to find the end of that trading day. Native tests
(40 cases) and server tests (44) pass; the guard is clean. `install.md` and `tools.md` are written.

Live result (2026-11-25, Sierra Chart 2883): `sc.ScrollToDateTime` puts the bar at the chart's right
edge (the last visible bar; confirmed on screen by the maintainer). `2026-11-25T08:30` scrolled to the
1-trade bar containing it (08:29:59.924); `2026-11-24` scrolled to that trading day's last bar
(15:59:59.982, per the chart's Session Times); a time before the first loaded bar and an invalid
time were refused.

Packaging (2026-11-25): the server csproj packs as the `acsil-mcp` dotnet tool (version 0.1.0 in the
csproj; `ServerInfo.Version` reads it). `release.yml` runs on `v*` tags: guard, native and server
tests, the DLL, a compressed single-file `acsil-mcp.exe` (~38 MB), the tool package, a GitHub
Release with all of them, and a NuGet push only when a `NUGET_API_KEY` secret exists. Locally, the
published exe and the tool installed from the package both answered an MCP handshake listing the
seven tools. Not yet run on GitHub.

Remaining: push, then tag v0.1.0 (the maintainer's call), and check the release run.

### CP5 — Optional

`get_chart_drawings`; zoom via `ChartBarSpacing` (new safety review first).

## Risks

- **Study not called while a chart is hidden or Sierra Chart is idle.** Requests time out; the
  error names the chart. Verify in CP1.
- **DLL reload mid-request.** The registry fails all pending requests on the last agent's
  `LastCallToFunction` before joining the thread.
- **Header drift.** A DLL built against old headers may lack newer `sc` members. Refresh
  `native/ACS_Source` from a current installation when a checkpoint needs a new member.
- **Payload size.** Keep the C++ cap and the `maxBars` default (1000) aligned; document costs in
  `tools.md`.

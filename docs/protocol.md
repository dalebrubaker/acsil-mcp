# Wire Protocol

AcsilMcp.dll listens on `127.0.0.1` (default port 22921, the agent study's Port input). The
acsil-mcp server connects as a client. Protocol version: **2** (`native/core/Version.h`,
`server/AcsilMcp.Server/ServerInfo.cs`). Version 2 added GET_SUMMARY, GET_BARS, and GET_STUDIES;
version 3 added GET_FILLS, SNAPSHOT, and the cursor in GET_SUMMARY; version 4 added SCROLL_TO.

## Framing

Every message is one frame: a 4-byte little-endian unsigned payload length, then that many bytes
of UTF-8 JSON. Payloads are limited to 64 MiB; a larger header closes the connection.

## Requests and replies

A client sends one request and waits for its reply before sending the next. Several clients may be
connected at once.

```json
{"id": 7, "cmd": "LIST_CHARTS"}
{"id": 7, "ok": true, "result": {"charts": [ ... ]}}
{"id": 8, "ok": false, "error": "no agent on chart Futures.Cht#9; call LIST_CHARTS for the available charts"}
```

- `id` is chosen by the client and echoed in the reply.
- `cmd` names the command.
- A request with a `chart` field (a chart id from `LIST_CHARTS`) is queued for that chart's agent
  and answered on Sierra Chart's thread the next time the agent study runs. If the agent does not
  run within the chart request timeout (study input, default 5 s), the reply is an error.
- Errors are replies with `ok: false`; the connection stays usable.

## Commands

### PING

Answered immediately. The server sends it after connecting and refuses a different
`protocolVersion`.

```json
{"protocolVersion": 1, "instanceId": "9f2c0b7e41d3a856", "agentCount": 2}
```

`instanceId` changes whenever the DLL's server restarts (for example after a DLL reload).

### LIST_CHARTS

Answered immediately from the agents' last reports.

```json
{"charts": [{
  "id": "Futures.Cht#3", "chartbook": "Futures.Cht", "chartNumber": 3,
  "name": "ESZ26 [CB] 1 Min #3", "symbol": "ESZ26", "timeZone": "America/New_York",
  "chartDataType": 2, "barPeriodType": 0, "barPeriodParam1": 60,
  "barCount": 1440, "firstBarTime": "2026-09-27T18:00:00", "lastBarTime": "2026-09-28T16:59:00",
  "lastUpdateAgeMs": 98, "pendingRequests": 0
}]}
```

- `chartDataType`, `barPeriodType`, and `barPeriodParam1` are ACSIL's `s_BarPeriod` fields
  (`ChartDataType`, `IntradayChartBarPeriodType`, `IntradayChartBarPeriodParameter1`).
- Times are chart-local wall-clock times, formatted `yyyy-MM-ddTHH:mm:ss`, in `timeZone`. They are
  empty strings when the chart has no bars.
- `lastUpdateAgeMs` is the time since the agent last ran. A large value means the chart is hidden
  or Sierra Chart is busy.
- `pendingRequests` counts requests waiting for that chart's agent.

- Times include `.fff` milliseconds when the time has them (tick and trade charts).

## Chart commands

These carry `"chart": "<id>"` and are answered by that chart's agent on Sierra Chart's thread
(`native/core/ChartCommands.cpp`). Values are raw: floats as Sierra Chart stores them (shortest
float form), non-finite values as `null`. The server applies downsampling and the null rules.

### GET_SUMMARY

```json
{"barCount": 1440, "tickSize": 0.25,
 "visible": {"first": 1300, "last": 1439, "firstTime": "2026-09-28T14:40:00", "lastTime": "2026-09-28T16:59:00"},
 "lastBar": {"index": 1439, "time": "2026-09-28T16:59:00", "open": 7065.25, "high": 7066.0, "low": 7065.0, "close": 7065.5, "volume": 412.0},
 "studies": [{"id": 4, "name": "Moving Average - Simple", "shortName": "SMA", "hidden": false, "dataStartIndex": 9,
              "subgraphs": [{"index": 0, "name": "MA"}]}]}
```

- `visible` and `lastBar` are omitted when the chart has no bars.
- `cursor` (`index`, `yValue`, `beyondLastBar`, and `time` when the index is a loaded bar) is the
  last pointer position over the chart. It is present only once a pointer event has arrived while
  the agent's "Report Cursor Bar" input is on. The index can be past the last bar (the fill space).
- `studies` lists every study on the chart except the agent, in Studies to Graph order. `id` is the
  study's `StudyGraphInstanceID`. `shortName` is omitted when not set. Only subgraphs with a name
  and data are listed.

### Bar ranges (GET_BARS, GET_STUDIES)

One of:

- `"first"` and `"last"`: bar indexes (0 = oldest loaded bar), clamped to the loaded bars;
- `"lastBars": n`: the most recent n bars;
- neither: the visible range.

A range longer than 50,000 bars keeps its most recent 50,000 and replies `"truncated": true`.
Both replies carry `barCount`, `first`, `last`, `truncated`, and `time` (one entry per bar).

### GET_BARS

```json
{"barCount": 1440, "first": 1438, "last": 1439, "truncated": false,
 "time": ["2026-09-28T16:58:00", "2026-09-28T16:59:00"],
 "open": [7065.0, 7065.25], "high": [...], "low": [...], "close": [...], "volume": [...],
 "numTrades": [...], "bidVolume": [...], "askVolume": [...]}
```

### GET_STUDIES

Optional `"studies": [4, 6]` limits the reply to those study ids; an unknown id is an error.

```json
{"barCount": 1440, "first": 1438, "last": 1439, "truncated": false, "time": [...],
 "studies": [{"id": 4, "name": "Moving Average - Simple", "shortName": "SMA", "hidden": false, "dataStartIndex": 9,
              "subgraphs": [{"index": 0, "name": "MA", "values": [7063.8, 7064.1]}]}]}
```

### GET_FILLS

Optional `"maxFills": n` (1–10,000, default 100) keeps the most recent n fills. Fills are for the
chart's symbol and trade account, oldest first; `index` is the fill's index in Sierra Chart's list.
`position` is `null` when Sierra Chart reports none. Read-only: see [safety.md](safety.md).

```json
{"fillCount": 7,
 "fills": [{"index": 6, "time": "2026-11-25T09:31:02.415", "side": "sell", "quantity": 1.0, "price": 7066.5,
            "positionQuantity": 0.0, "simulated": true, "internalOrderId": 1006, "source": "Chart DOM"}],
 "position": {"symbol": "[Sim]MESZ26-CME", "tradeAccount": "Sim1", "quantity": 0.0, "averagePrice": 0.0,
              "openProfitLoss": 0.0, "dailyProfitLoss": 6.25, "priceHighDuringPosition": 0.0,
              "priceLowDuringPosition": 0.0, "lastFillTime": "2026-11-25T09:31:02", "workingOrdersExist": false}}
```

`side` is `"buy"`, `"sell"`, or `""`. `source` and `note` are omitted when empty; `lastFillTime`
when there is none.

### SNAPSHOT

The agent asks Sierra Chart to save a PNG of its chart (`SaveChartImageToFileExtended`, width and
height 0, no overlays) to a path it chooses under `%TEMP%\acsil-mcp`, and replies at once:

```json
{"path": "C:\\Users\\me\\AppData\\Local\\Temp\\acsil-mcp\\MyChartbook.Cht_1-3.png"}
```

Sierra Chart writes the file after the study function returns. The client waits for it to appear
and stop growing, and deletes it after reading. If two SNAPSHOT requests reach one agent in the
same study call, Sierra Chart keeps only the last; the acsil-mcp server sends one at a time.

### SCROLL_TO

The only command that changes anything: it scrolls the chart ([safety.md](safety.md)).
`"time"` is chart-local `yyyy-MM-dd` or `yyyy-MM-ddTHH:mm[:ss[.f to .fff]]` (`T` or a space).

- A time picks the bar that contains it (`GetContainingIndexForSCDateTime`); after the last bar,
  the last bar.
- A date alone picks the last loaded bar of that trading day, which ends where the next trading
  day starts (`GetStartDateTimeForTradingDate`, from the chart's Session Times).
- Errors: an invalid time, a time before the first loaded bar, a trading day with no loaded bars.

The agent sets `sc.ScrollToDateTime` to the chosen bar's own time and replies at once; Sierra
Chart scrolls after the study function returns. The client reads the visible range with later
GET_SUMMARY requests to see the result.

```json
{"targetIndex": 10504112, "targetTime": "2026-11-25T09:30:00.183"}
```

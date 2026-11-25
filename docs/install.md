# Installing acsil-mcp

acsil-mcp has two parts: `AcsilMcp.dll`, a Sierra Chart custom study DLL, and the `acsil-mcp`
server that your AI assistant (the MCP client) starts. They talk over loopback TCP on your machine
only. Windows is required; Sierra Chart is Windows-only.

## 1. Get the files

**From a release.** Each [GitHub Release](https://github.com/dalebrubaker/acsil-mcp/releases) has
`AcsilMcp.dll` (+ `.pdb`) and `acsil-mcp.exe`, a self-contained server that needs no .NET install.
Copy `AcsilMcp.dll` into `<Sierra Chart>\Data` while Sierra Chart has released its DLLs (Analysis >>
Build Custom Studies DLL >> Release All DLLs, then Allow Load). Register `acsil-mcp.exe` as the
server command in step 3 instead of the launcher script. When the package is on NuGet,
`dotnet tool install -g acsil-mcp` installs the server as the `acsil-mcp` command (needs the .NET 10
runtime). Use a DLL and a server from the same release; they check each other's protocol version.

**From source.** Follow "Building" in the [README](../README.md). A `Release|x64` build of `AcsilMcp.sln` produces:

- `native\x64\Release\AcsilMcp.dll` (and `.pdb`), the study DLL;
- `server\AcsilMcp.Server\bin\Release\net10.0\acsil-mcp.dll`, the server.

With `native\AcsilMcp.user.props` listing your Sierra Chart installations, each build also copies
the study DLL into their `Data` folders. Each entry needs the instance's **UDP Port**, from
**Global Settings >> Sierra Chart Server Settings >> UDP Port** in that instance, so the build can
ask exactly that instance to release and reload its DLLs. Every instance has its own UDP port; using
another instance's port makes the copy fail with "locked by SierraChart_64.exe".

```xml
<Project>
    <ItemGroup>
        <SierraChartInstance Include="D:\SierraChart">
            <UdpPort>22912</UdpPort>
        </SierraChartInstance>
    </ItemGroup>
</Project>
```

Without that file, copy `AcsilMcp.dll` into `<Sierra Chart>\Data` yourself while Sierra Chart has
released its DLLs (Analysis >> Build Custom Studies DLL >> Release All DLLs, then Allow Load).

## 2. Add the agent study to each chart

In Sierra Chart: **Analysis >> Studies >> Add Custom Study >> AcsilMcp >> ACSIL MCP Chart Agent**.
Only charts with this study are visible to the assistant. One agent per chart; a second one on the
same chart stays inactive.

| Input | Default | Meaning |
|---|---|---|
| Port (127.0.0.1) | 22921 | Loopback TCP port the server connects to. One listener serves every chart in the Sierra Chart process; it takes the port of the first agent and keeps it until every agent is removed. |
| Chart Request Timeout (ms) | 5000 | How long a request waits for this chart's agent to run. |
| Report Cursor Bar (pointer events) | Yes | Lets `get_chart_summary` report the bar under the mouse pointer. Turn off if pointer, drawing-tool, or chart-trading behaviour changes. |

The Message Log shows `acsil-mcp: listening on 127.0.0.1:22921 (started by the agent on <chart>)`
when the listener starts.

**The Port input is not the UDP Port.** The study's Port (TCP, default 22921) is for the MCP
server. Sierra Chart's UDP Port (Server Settings) is only for the build's release/reload commands.

## 3. Register the server with your MCP client

With a release, the command is the path to `acsil-mcp.exe` (or `acsil-mcp` for the dotnet tool),
with no arguments, for example `claude mcp add acsil-mcp -- C:\Tools\acsil-mcp.exe`.

From source, use `scripts\run-mcp-server.cmd`. It copies the Release build to a temp folder and runs it from
there, so you can rebuild while the client is connected; reconnecting picks up the new build.

**Claude Code** (from the repository folder):

```powershell
claude mcp add acsil-mcp -- cmd /c E:\path\to\acsil-mcp\scripts\run-mcp-server.cmd
```

**Claude Desktop** (`%APPDATA%\Claude\claude_desktop_config.json`):

```json
{
  "mcpServers": {
    "acsil-mcp": {
      "command": "cmd",
      "args": ["/c", "E:\\path\\to\\acsil-mcp\\scripts\\run-mcp-server.cmd"]
    }
  }
}
```

**Codex** (`%USERPROFILE%\.codex\config.toml`):

```toml
[mcp_servers.acsil-mcp]
command = "cmd"
args = ["/c", "E:\\path\\to\\acsil-mcp\\scripts\\run-mcp-server.cmd"]
```

If you changed the study's Port, append `--port N` to the arguments or set `ACSIL_MCP_PORT`.

## 4. Check it

Ask the assistant to list your charts (`list_charts`). Each chart with an agent is listed with its
symbol, bar period, and `lastUpdateAgeMs`.

## Troubleshooting

| Symptom | Cause and fix |
|---|---|
| "Cannot reach AcsilMcp.dll on 127.0.0.1:22921" | No agent study is loaded, or the listener uses another port. The Message Log line "listening on …" shows the port. |
| Message Log: "the server listens on port N … not this agent's Port M" | Another agent started the listener first with its Port. The message names the charts holding it; give every agent the same Port, or remove them all and add one back. |
| "AcsilMcp.dll speaks protocol N but this server speaks M" | The DLL in Sierra Chart and the server come from different builds. Build both, let the DLL deploy, and reconnect the MCP client. |
| Requests to one chart time out | The chart is hidden or Sierra Chart is busy: its agent only answers when the chart updates. `lastUpdateAgeMs` in `list_charts` shows how long it has been. |
| Build: "Could not copy … AcsilMcp.dll … locked by SierraChart_64.exe" | The `UdpPort` in `AcsilMcp.user.props` is not that instance's UDP Port, so it never released the DLL. |
| `get_chart_summary` never shows `cursor` | "Report Cursor Bar" is off, or the pointer has not been over the chart since the study loaded. After updating from a build before pointer events were set at study setup, remove and re-add the agent study. |
| `get_chart_fills` returns no fills right after a reload | Sierra Chart loads fills asynchronously; ask again shortly. |

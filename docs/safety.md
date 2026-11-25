# Safety Boundary

acsil-mcp lets an AI assistant look at Sierra Chart charts. It must never be able to trade.

## Never

The DLL and the server must never:

- place, modify, replace, cancel, or transmit an order;
- flatten, reverse, or otherwise change a position;
- change the trade account, trading connection, or auto-trading state;
- change chart data, study settings, or chartbooks.

`scripts/check-no-trading.ps1` fails CI if the project's C++ sources reference ACSIL trading
APIs. It scans `native/core` and `native/adapter`; the Sierra Chart headers are excluded.

## Allowed mutations

Every mutation is a separately typed, reviewed MCP tool, never a generic command dispatcher.
Add a row here, with review, before exposing a new one.

| Tool | ACSIL | Effect |
|---|---|---|
| `move_chart_to_time` (CP4) | `sc.ScrollToDateTime` on the chart's own agent, set to a loaded bar's own time | Scrolls the chart, as the user could with the scroll bar; changes no data, setting, study, drawing, or zoom. Times before the first loaded bar are refused |

## Allowed trade-data reads

Reading the user's own fills and position is allowed. These calls return copies and change
nothing. Add a row here, with review, before calling another trade-data function.

| Call | Used by | Notes |
|---|---|---|
| `sc.GetOrderFillArraySize`, `sc.GetOrderFillEntry` | `get_chart_fills` (CP3) | The chart's symbol and trade account only |
| `sc.GetTradePosition` | `get_chart_fills` (CP3) | Copies the current position into `s_SCPositionData` |
| `sc.MaintainTradeStatisticsAndTradesData = 1` | Agent study defaults | Keeps the chart's fills loaded so they can be read; changes no order, position, or account |

Simulated fills and positions are returned in Trade Simulation Mode, real ones otherwise, as
Sierra Chart decides.

## Other study settings

| Setting | Why |
|---|---|
| `sc.ReceivePointerEvents = ACS_RECEIVE_POINTER_EVENTS_ALWAYS` (set in `SetDefaults`; the study input turns it off) | Keeps `sc.ActiveToolIndex` current for the cursor bar. The agent only reads the index and never acts on a pointer event. Turn the input off if pointer, drawing-tool, or chart-trading behaviour changes. |
| `sc.SaveChartImageToFileExtended(chart, path, 0, 0, 0)` | Snapshot. Width and height 0 never resize the chart; the DLL picks the path under `%TEMP%\acsil-mcp`, never a caller. |

## Exposure

- Only charts with the "ACSIL MCP Chart Agent" study are visible.
- The DLL listens on `127.0.0.1` only. The server speaks MCP over stdio. Nothing is exposed to
  the network.

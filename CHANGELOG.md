# Changelog

## Unreleased (0.1.0)

First release. Seven MCP tools over charts that have the "ACSIL MCP Chart Agent" study
([docs/tools.md](docs/tools.md)):

- `list_charts`: charts with an agent across all open chartbooks.
- `get_chart_summary`: visible range, last bar, studies, and the bar under the mouse pointer with
  its OHLCV and study values.
- `get_chart_bars`: OHLCV (optionally trades and bid/ask volume) for the visible range, an index
  range, or the last N bars; larger ranges are merged into `maxBars` rows.
- `get_chart_studies`: every named subgraph's values, null before a study's first computed bar.
- `get_chart_fills`: fills and the trade position for the chart's symbol and account (read-only).
- `get_chart_snapshot`: a PNG of the chart, scaled down; the chart is never resized.
- `move_chart_to_time`: scrolls a chart to a time or trading day; the only mutation.

Also: wire protocol 4 ([docs/protocol.md](docs/protocol.md)); the no-trading guard and safety
boundary ([docs/safety.md](docs/safety.md)); Sierra Chart deploy on build;
`scripts/run-mcp-server.cmd` for running the server while rebuilding; install guide
([docs/install.md](docs/install.md)); releases with `AcsilMcp.dll`, a self-contained
`acsil-mcp.exe`, and a `dotnet tool` package.

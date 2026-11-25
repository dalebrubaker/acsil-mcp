# acsil-mcp tools

Every tool works on charts that have the **ACSIL MCP Chart Agent** study (see
[install.md](install.md)). Chart ids come from `list_charts`, for example `MyChartbook.Cht#1`.
Times are the chart's local wall-clock times in its `timeZone`, formatted
`yyyy-MM-ddTHH:mm:ss`, with `.fff` milliseconds on tick and trade charts. Bar indexes start at 0
with the oldest loaded bar.

Failures come back as `{"error": "..."}` naming the chart and the reason.

All tools only read, except `move_chart_to_time`, which scrolls a chart. None can trade; see
[safety.md](safety.md).

## Speed and size

`list_charts` is answered at once. Every other tool waits for the chart's agent to run, which
happens on the chart's next update (normally within the Chart Update Interval, about 100 ms; longer
when the chart is hidden or Sierra Chart is busy; 5 s timeout by default).

Bar and study replies grow with the range. One call reads at most 50,000 bars (the most recent of
the range). Above `maxBars` (default 1000) bars are merged, so a default call returns at most 1000
rows. A 1000-row `get_chart_bars` reply is roughly 100 KB of JSON; prefer `lastBars` or the visible
range over whole charts.

## list_charts

No parameters. Lists charts with an agent across all open chartbooks: `id`, `chartbook`,
`chartNumber`, `name`, `symbol`, `barPeriod` (as the chart title shows it, for example `1 Min`),
`timeZone`, `barCount`, `firstBarTime`, `lastBarTime`, `lastUpdateAgeMs` (a large value means the
chart is hidden or Sierra Chart is busy), and `pendingRequests`.

## get_chart_summary

| Parameter | Meaning |
|---|---|
| `chartId` | Chart id |

Returns `symbol`, `barPeriod`, `timeZone`, `tickSize`, `barCount`; `visible` (first/last index and
time of the bars on screen); `lastBar` (OHLCV, may still be forming); `studies` (id, name, short
name, hidden, subgraph names); and `cursor` once the mouse pointer has been over the chart with the
Pointer, Chart Values, or Hand tool: the bar's index and time, `yValue` (the price at the pointer),
the bar's OHLCV, and every study's value there. `beyondLastBar` is true when the pointer is in the
empty space right of the last bar.

## get_chart_bars

| Parameter | Default | Meaning |
|---|---|---|
| `chartId` | | Chart id |
| `visibleOnly` | true | Only the bars on screen; false for every loaded bar |
| `fromIndex`, `toIndex` | | An index range (both required); overrides `visibleOnly` |
| `lastBars` | | The most recent N bars; overrides `visibleOnly` |
| `maxBars` | 1000 | Most rows (1–50,000) |
| `includeVolumeDetail` | false | Adds `numTrades`, `bidVolume`, `askVolume` |

Each row has `index`, `time`, `open`, `high`, `low`, `close`, `volume`. When the range has more
than `maxBars` bars, consecutive bars are merged into `maxBars` rows (open of the first, highest
high, lowest low, close of the last, summed volumes) and `barsMerged` says how many; `time` and
`index` are the first merged bar's. `truncated` is true when the range exceeded 50,000 bars.

## get_chart_studies

| Parameter | Default | Meaning |
|---|---|---|
| `chartId` | | Chart id |
| `studyIds` | all | Study ids from `get_chart_summary` |
| `visibleOnly`, `fromIndex`, `toIndex`, `lastBars`, `maxBars` | | As in `get_chart_bars` |

Returns `time` (one entry per value) and, per study, every named subgraph with its `values`. A
value is null before the study's first computed bar (`dataStartIndex`) and at the last loaded bar,
which may still be forming. Sierra Chart stores 0 where a study computed nothing, so a 0 may mean
"no value". When downsampled, each value is the study's value at the bucket's last bar and `time`
is that bar's time. Study inputs are not returned yet.

## get_chart_fills

| Parameter | Default | Meaning |
|---|---|---|
| `chartId` | | Chart id |
| `maxFills` | 100 | Most recent fills (1–10,000) |

Returns the fills for the chart's symbol and trade account, oldest first (`time`, `side`,
`quantity`, `price`, `positionQuantity` after the fill, `simulated`, `internalOrderId`, `source`,
`note`) and the current `position` (`symbol`, `tradeAccount`, `quantity`, `averagePrice`,
`openProfitLoss`, `dailyProfitLoss`, high/low during the position, `lastFillTime`,
`workingOrdersExist`). Trade Simulation Mode decides whether simulated or real data is returned.

## get_chart_snapshot

| Parameter | Default | Meaning |
|---|---|---|
| `chartId` | | Chart id |
| `maxWidth` | 1280 | Largest image width in pixels (200–4000) |

Returns a PNG of the chart as drawn now, scaled down (never up), plus its size. The chart window
is never resized. Works on hidden charts; windows overlapping the chart are not included. Takes
the agent's wait plus the time Sierra Chart needs to write the image.

## move_chart_to_time

| Parameter | Meaning |
|---|---|
| `chartId` | Chart id |
| `time` | `yyyy-MM-dd` or `yyyy-MM-ddTHH:mm[:ss[.fff]]`, chart-local |

Scrolls the chart so the bar at `time` is the last bar on screen, at the chart's right edge, and
changes nothing else. A time picks the
bar that contains it; a time after the last bar picks the last bar. A date alone picks the last bar
of that trading day according to the chart's Session Times. Times before the first loaded bar are
refused. Returns `targetIndex`, `targetTime`, the `visible` range after the scroll, and `onScreen`.

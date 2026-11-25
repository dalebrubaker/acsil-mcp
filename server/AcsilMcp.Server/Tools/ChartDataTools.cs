using System.ComponentModel;
using System.Text.Json;
using System.Text.Json.Nodes;
using Microsoft.Extensions.Logging;
using ModelContextProtocol.Server;

namespace AcsilMcp.Server.Tools;

public sealed record VisibleRange(int FirstIndex, int LastIndex, int Bars, string FirstTime, string LastTime);

public sealed record LastBar(int Index, string Time, double? Open, double? High, double? Low, double? Close, double? Volume);

public sealed record StudySummary(int Id, string Name, string? ShortName, bool Hidden, IReadOnlyList<string> Subgraphs);

public sealed record CursorStudyValue(int StudyId, string Study, string Subgraph, double? Value);

public sealed record CursorBar(
    int Index,
    string? Time,
    double YValue,
    bool BeyondLastBar,
    BarRow? Bar = null,
    IReadOnlyList<CursorStudyValue>? StudyValues = null);

public sealed record ChartSummaryResult(
    string Id,
    string Name,
    string Symbol,
    string BarPeriod,
    string TimeZone,
    double TickSize,
    int BarCount,
    VisibleRange? Visible,
    LastBar? LastBar,
    CursorBar? Cursor,
    IReadOnlyList<StudySummary> Studies);

public sealed record BarRow(
    int Index,
    string Time,
    double? Open,
    double? High,
    double? Low,
    double? Close,
    double? Volume,
    double? NumTrades = null,
    double? BidVolume = null,
    double? AskVolume = null,
    int? BarsMerged = null);

public sealed record BarsResult(
    string ChartId,
    int BarCount,
    int FirstIndex,
    int LastIndex,
    int SourceBars,
    bool Truncated,
    bool Downsampled,
    string? Note,
    IReadOnlyList<BarRow> Bars);

public sealed record SubgraphSeries(int Index, string Name, IReadOnlyList<double?> Values);

public sealed record StudySeries(int Id, string Name, string? ShortName, bool Hidden, int DataStartIndex, IReadOnlyList<SubgraphSeries> Subgraphs);

public sealed record StudiesResult(
    string ChartId,
    int BarCount,
    int FirstIndex,
    int LastIndex,
    int SourceBars,
    bool Truncated,
    bool Downsampled,
    string? Note,
    IReadOnlyList<string> Time,
    IReadOnlyList<StudySeries> Studies);

/// <summary>get_chart_summary, get_chart_bars, get_chart_studies (CP2).</summary>
[McpServerToolType]
public sealed class ChartDataTools
{
    public const int DefaultMaxBars = 1000;

    /// <summary>Per-request bar cap of AcsilMcp.dll (kMaxBarsPerRequest in native/core/ChartCommands.h).</summary>
    public const int DllMaxBars = 50000;

    private const string RangeHelp =
        "Bars are chosen by, in order: `fromIndex` and `toIndex` (bar indexes, 0 = oldest loaded bar, both required); " +
        "`lastBars` (the most recent N bars); `visibleOnly` = true (default: the bars on screen now); " +
        "or `visibleOnly` = false (every loaded bar). At most 50000 bars are read per call (the most recent of the range). ";

    [McpServerTool(Name = "get_chart_summary", ReadOnly = true)]
    [Description(
        "Summarizes one chart: symbol, bar period, time zone, tick size, loaded bar count, the visible range " +
        "(bar indexes and times on screen now), the last bar's OHLCV, and the chart's studies with their ids and " +
        "subgraph names (use the ids with get_chart_studies). Times are chart-local wall-clock times in `timeZone`. " +
        "The last bar may still be forming. `cursor` is the bar under the mouse pointer (last known position, with its OHLCV " +
        "and every study's value there) once the pointer has moved over the chart with the Pointer, Chart Values, or Hand " +
        "tool; `yValue` is the price-scale value at the pointer. It is omitted until then.")]
    public static async Task<string> GetChartSummary(
        AgentClient client,
        ILogger<ChartDataTools> logger,
        [Description("Chart id from list_charts, for example \"MyChartbook.Cht#1\".")] string chartId,
        CancellationToken cancellationToken = default)
    {
        try
        {
            var charts = ChartTools.ToListChartsResult(
                await client.SendAsync("LIST_CHARTS", cancellationToken: cancellationToken).ConfigureAwait(false));
            var chart = charts.Charts.FirstOrDefault(c => c.Id == chartId)
                ?? throw new AgentException(UnknownChart(chartId, charts));

            var result = await client.SendAsync("GET_SUMMARY", new JsonObject { ["chart"] = chartId }, cancellationToken)
                .ConfigureAwait(false);

            // The cursor bar's OHLCV and study values come from the same commands as any other bar.
            JsonElement? cursorBars = null;
            JsonElement? cursorStudies = null;
            if (result.TryGetProperty("cursor", out var cursor) && !cursor.GetProperty("beyondLastBar").GetBoolean())
            {
                var index = cursor.GetProperty("index").GetInt32();
                var range = new JsonObject { ["chart"] = chartId, ["first"] = index, ["last"] = index };
                cursorBars = await client.SendAsync("GET_BARS", range, cancellationToken).ConfigureAwait(false);
                cursorStudies = await client.SendAsync("GET_STUDIES", range, cancellationToken).ConfigureAwait(false);
            }
            return McpJson.Serialize(ToSummaryResult(chart, result, cursorBars, cursorStudies));
        }
        catch (AgentException ex)
        {
            logger.LogWarning(ex, "get_chart_summary failed");
            return McpJson.Error(ex.Message);
        }
    }

    [McpServerTool(Name = "get_chart_bars", ReadOnly = true)]
    [Description(
        "Returns a chart's bars (OHLCV) with their indexes and chart-local times. " + RangeHelp +
        "When the range has more than `maxBars` bars, consecutive bars are merged into `maxBars` rows (open of the first, " +
        "highest high, lowest low, close of the last, summed volume; `barsMerged` says how many) so highs and lows are never lost. " +
        "The last loaded bar may still be forming.")]
    public static async Task<string> GetChartBars(
        AgentClient client,
        ILogger<ChartDataTools> logger,
        [Description("Chart id from list_charts.")] string chartId,
        [Description("Default true: only the bars on screen. Ignored when fromIndex/toIndex or lastBars is given.")] bool visibleOnly = true,
        [Description("First bar index of the range (0 = oldest loaded bar). Requires toIndex.")] int? fromIndex = null,
        [Description("Last bar index of the range. Requires fromIndex.")] int? toIndex = null,
        [Description("The most recent N bars.")] int? lastBars = null,
        [Description("Most rows to return (1-50000, default 1000); larger ranges are merged.")] int maxBars = DefaultMaxBars,
        [Description("Also return number of trades, bid volume, and ask volume per bar.")] bool includeVolumeDetail = false,
        CancellationToken cancellationToken = default)
    {
        try
        {
            var arguments = RangeArguments(chartId, visibleOnly, fromIndex, toIndex, lastBars);
            CheckMaxBars(maxBars);
            var result = await client.SendAsync("GET_BARS", arguments, cancellationToken).ConfigureAwait(false);
            return McpJson.Serialize(ToBarsResult(chartId, result, maxBars, includeVolumeDetail));
        }
        catch (Exception ex) when (ex is AgentException or ArgumentException)
        {
            logger.LogWarning(ex, "get_chart_bars failed");
            return McpJson.Error(ex.Message);
        }
    }

    [McpServerTool(Name = "get_chart_studies", ReadOnly = true)]
    [Description(
        "Returns study values (every named subgraph) for a range of bars, with the bar times in `time`. " + RangeHelp +
        "When the range has more than `maxBars` bars, it is split into `maxBars` buckets and each value is the study's value at " +
        "the bucket's last bar (`time` is that bar's time). A value is null before the study's first computed bar " +
        "(`dataStartIndex`) and at the last loaded bar, which may still be forming. Sierra Chart stores 0 where a study " +
        "computed nothing, so a 0 may mean \"no value\".")]
    public static async Task<string> GetChartStudies(
        AgentClient client,
        ILogger<ChartDataTools> logger,
        [Description("Chart id from list_charts.")] string chartId,
        [Description("Study ids from get_chart_summary; omit for every study on the chart.")] int[]? studyIds = null,
        [Description("Default true: only the bars on screen. Ignored when fromIndex/toIndex or lastBars is given.")] bool visibleOnly = true,
        [Description("First bar index of the range (0 = oldest loaded bar). Requires toIndex.")] int? fromIndex = null,
        [Description("Last bar index of the range. Requires fromIndex.")] int? toIndex = null,
        [Description("The most recent N bars.")] int? lastBars = null,
        [Description("Most values per subgraph (1-50000, default 1000); larger ranges are bucketed.")] int maxBars = DefaultMaxBars,
        CancellationToken cancellationToken = default)
    {
        try
        {
            var arguments = RangeArguments(chartId, visibleOnly, fromIndex, toIndex, lastBars);
            CheckMaxBars(maxBars);
            if (studyIds is { Length: > 0 })
            {
                arguments["studies"] = new JsonArray(studyIds.Select(id => (JsonNode)id).ToArray());
            }
            var result = await client.SendAsync("GET_STUDIES", arguments, cancellationToken).ConfigureAwait(false);
            return McpJson.Serialize(ToStudiesResult(chartId, result, maxBars));
        }
        catch (Exception ex) when (ex is AgentException or ArgumentException)
        {
            logger.LogWarning(ex, "get_chart_studies failed");
            return McpJson.Error(ex.Message);
        }
    }

    /// <summary>Builds the DLL's range arguments (docs/protocol.md) from the tool parameters.</summary>
    public static JsonObject RangeArguments(string chartId, bool visibleOnly, int? fromIndex, int? toIndex, int? lastBars)
    {
        if (string.IsNullOrWhiteSpace(chartId))
        {
            throw new ArgumentException("chartId is required; list_charts gives the ids.");
        }

        var arguments = new JsonObject { ["chart"] = chartId };
        if (fromIndex.HasValue != toIndex.HasValue)
        {
            throw new ArgumentException("Pass both fromIndex and toIndex, or neither.");
        }
        if (fromIndex.HasValue && lastBars.HasValue)
        {
            throw new ArgumentException("Pass fromIndex/toIndex or lastBars, not both.");
        }

        if (fromIndex.HasValue)
        {
            if (fromIndex > toIndex)
            {
                throw new ArgumentException("fromIndex must not be greater than toIndex.");
            }
            arguments["first"] = fromIndex.Value;
            arguments["last"] = toIndex!.Value;
        }
        else if (lastBars.HasValue)
        {
            if (lastBars < 1)
            {
                throw new ArgumentException("lastBars must be at least 1.");
            }
            arguments["lastBars"] = lastBars.Value;
        }
        else if (!visibleOnly)
        {
            arguments["first"] = 0;
            arguments["last"] = int.MaxValue;
        }
        return arguments;
    }

    public static ChartSummaryResult ToSummaryResult(
        ChartSummary chart, JsonElement result, JsonElement? cursorBars = null, JsonElement? cursorStudies = null)
    {
        CursorBar? cursor = null;
        if (result.TryGetProperty("cursor", out var c))
        {
            cursor = new CursorBar(
                c.GetProperty("index").GetInt32(),
                c.TryGetProperty("time", out var time) ? time.GetString() : null,
                c.GetProperty("yValue").GetDouble(),
                c.GetProperty("beyondLastBar").GetBoolean());

            if (cursorBars is { } bars)
            {
                cursor = cursor with { Bar = ToBarsResult(chart.Id, bars, 1, includeVolumeDetail: false).Bars.FirstOrDefault() };
            }
            if (cursorStudies is { } studyReply)
            {
                cursor = cursor with
                {
                    StudyValues = ToStudiesResult(chart.Id, studyReply, 1).Studies
                        .SelectMany(study => study.Subgraphs.Select(subgraph =>
                            new CursorStudyValue(study.Id, study.ShortName ?? study.Name, subgraph.Name, subgraph.Values.FirstOrDefault())))
                        .ToList()
                };
            }
        }

        VisibleRange? visible = null;
        if (result.TryGetProperty("visible", out var v))
        {
            var first = v.GetProperty("first").GetInt32();
            var last = v.GetProperty("last").GetInt32();
            visible = new VisibleRange(first, last, last - first + 1,
                v.GetProperty("firstTime").GetString()!, v.GetProperty("lastTime").GetString()!);
        }

        LastBar? lastBar = null;
        if (result.TryGetProperty("lastBar", out var b))
        {
            lastBar = new LastBar(b.GetProperty("index").GetInt32(), b.GetProperty("time").GetString()!,
                Number(b, "open"), Number(b, "high"), Number(b, "low"), Number(b, "close"), Number(b, "volume"));
        }

        var studies = result.GetProperty("studies").EnumerateArray()
            .Select(s => new StudySummary(
                s.GetProperty("id").GetInt32(),
                s.GetProperty("name").GetString()!,
                s.TryGetProperty("shortName", out var shortName) ? shortName.GetString() : null,
                s.GetProperty("hidden").GetBoolean(),
                s.GetProperty("subgraphs").EnumerateArray().Select(g => g.GetProperty("name").GetString()!).ToList()))
            .ToList();

        return new ChartSummaryResult(chart.Id, chart.Name, chart.Symbol, chart.BarPeriod, chart.TimeZone,
            result.GetProperty("tickSize").GetDouble(), result.GetProperty("barCount").GetInt32(), visible, lastBar, cursor, studies);
    }

    public static BarsResult ToBarsResult(string chartId, JsonElement result, int maxBars, bool includeVolumeDetail)
    {
        var range = ReadRange(result);
        var time = Strings(result.GetProperty("time"));
        var open = Numbers(result.GetProperty("open"));
        var high = Numbers(result.GetProperty("high"));
        var low = Numbers(result.GetProperty("low"));
        var close = Numbers(result.GetProperty("close"));
        var volume = Numbers(result.GetProperty("volume"));
        var trades = includeVolumeDetail ? Numbers(result.GetProperty("numTrades")) : null;
        var bid = includeVolumeDetail ? Numbers(result.GetProperty("bidVolume")) : null;
        var ask = includeVolumeDetail ? Numbers(result.GetProperty("askVolume")) : null;

        var buckets = Downsample.Buckets(time.Count, maxBars);
        var downsampled = buckets.Count < time.Count;
        var rows = buckets.Select(bucket => new BarRow(
                range.First + bucket.Start,
                time[bucket.Start],
                Downsample.First(open, bucket),
                Downsample.Max(high, bucket),
                Downsample.Min(low, bucket),
                Downsample.Last(close, bucket),
                Downsample.Sum(volume, bucket),
                trades is null ? null : Downsample.Sum(trades, bucket),
                bid is null ? null : Downsample.Sum(bid, bucket),
                ask is null ? null : Downsample.Sum(ask, bucket),
                downsampled ? bucket.Count : null))
            .ToList();

        return new BarsResult(chartId, range.BarCount, range.First, range.Last, time.Count, range.Truncated, downsampled,
            Note(range, downsampled, time.Count, rows.Count, "rows"), rows);
    }

    public static StudiesResult ToStudiesResult(string chartId, JsonElement result, int maxBars)
    {
        var range = ReadRange(result);
        var time = Strings(result.GetProperty("time"));
        var buckets = Downsample.Buckets(time.Count, maxBars);
        var downsampled = buckets.Count < time.Count;
        var formingIndex = range.BarCount - 1;

        var studies = result.GetProperty("studies").EnumerateArray().Select(study =>
        {
            var dataStart = study.GetProperty("dataStartIndex").GetInt32();
            var subgraphs = study.GetProperty("subgraphs").EnumerateArray().Select(subgraph =>
            {
                var values = Numbers(subgraph.GetProperty("values"));
                for (var i = 0; i < values.Count; i++)
                {
                    var barIndex = range.First + i;
                    if (barIndex < dataStart || barIndex == formingIndex)
                    {
                        values[i] = null;
                    }
                }
                IReadOnlyList<double?> output = downsampled
                    ? buckets.Select(bucket => values[bucket.End]).ToList()
                    : values;
                return new SubgraphSeries(subgraph.GetProperty("index").GetInt32(), subgraph.GetProperty("name").GetString()!, output);
            }).ToList();

            return new StudySeries(
                study.GetProperty("id").GetInt32(),
                study.GetProperty("name").GetString()!,
                study.TryGetProperty("shortName", out var shortName) ? shortName.GetString() : null,
                study.GetProperty("hidden").GetBoolean(),
                dataStart,
                subgraphs);
        }).ToList();

        var outputTime = downsampled ? buckets.Select(bucket => time[bucket.End]).ToList() : time;
        return new StudiesResult(chartId, range.BarCount, range.First, range.Last, time.Count, range.Truncated, downsampled,
            Note(range, downsampled, time.Count, buckets.Count, "values per subgraph"), outputTime, studies);
    }

    private readonly record struct ReadRangeResult(int BarCount, int First, int Last, bool Truncated);

    private static ReadRangeResult ReadRange(JsonElement result) => new(
        result.GetProperty("barCount").GetInt32(),
        result.GetProperty("first").GetInt32(),
        result.GetProperty("last").GetInt32(),
        result.GetProperty("truncated").GetBoolean());

    private static string? Note(ReadRangeResult range, bool downsampled, int sourceBars, int outputCount, string unit)
    {
        var notes = new List<string>();
        if (range.Truncated)
        {
            notes.Add($"The range had more than {DllMaxBars} bars; only the most recent {DllMaxBars} were read.");
        }
        if (downsampled)
        {
            notes.Add($"{sourceBars} bars were reduced to {outputCount} {unit}; raise maxBars or narrow the range for every bar.");
        }
        return notes.Count == 0 ? null : string.Join(" ", notes);
    }

    private static void CheckMaxBars(int maxBars)
    {
        if (maxBars is < 1 or > DllMaxBars)
        {
            throw new ArgumentException($"maxBars must be between 1 and {DllMaxBars}.");
        }
    }

    private static string UnknownChart(string chartId, ListChartsResult charts) =>
        charts.Charts.Count == 0
            ? $"No chart has the ACSIL MCP Chart Agent study, so chart \"{chartId}\" is not available."
            : $"No chart \"{chartId}\". Charts with an agent: {string.Join(", ", charts.Charts.Select(c => c.Id))}.";

    private static double? Number(JsonElement element, string name) =>
        element.TryGetProperty(name, out var value) && value.ValueKind == JsonValueKind.Number ? value.GetDouble() : null;

    private static List<double?> Numbers(JsonElement array) =>
        array.EnumerateArray().Select(v => v.ValueKind == JsonValueKind.Number ? v.GetDouble() : (double?)null).ToList();

    private static List<string> Strings(JsonElement array) =>
        array.EnumerateArray().Select(v => v.GetString()!).ToList();
}

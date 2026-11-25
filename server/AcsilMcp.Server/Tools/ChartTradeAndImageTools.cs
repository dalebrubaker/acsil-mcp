using System.ComponentModel;
using System.Runtime.InteropServices;
using System.Text.Json;
using System.Text.Json.Nodes;
using Microsoft.Extensions.Logging;
using ModelContextProtocol.Protocol;
using ModelContextProtocol.Server;

namespace AcsilMcp.Server.Tools;

public sealed record FillRow(
    int Index,
    string Time,
    string Side,
    double Quantity,
    double Price,
    double PositionQuantity,
    bool Simulated,
    long InternalOrderId,
    string? Source,
    string? Note);

public sealed record PositionResult(
    string Symbol,
    string TradeAccount,
    double Quantity,
    double AveragePrice,
    double OpenProfitLoss,
    double DailyProfitLoss,
    double? PriceHighDuringPosition,
    double? PriceLowDuringPosition,
    string? LastFillTime,
    bool WorkingOrdersExist);

public sealed record FillsResult(string ChartId, int FillCount, IReadOnlyList<FillRow> Fills, PositionResult? Position, string? Note);

public sealed record SnapshotResult(string ChartId, int Width, int Height, int OriginalWidth, int OriginalHeight);

/// <summary>get_chart_fills and get_chart_snapshot (CP3). Read-only: see docs/safety.md.</summary>
[McpServerToolType]
public sealed class ChartTradeAndImageTools
{
    public const int DefaultFills = 100;
    public const int MaxFills = 10000;
    public const int DefaultMaxWidth = 1280;

    /// <summary>How long to wait for Sierra Chart to write the PNG after the agent asked for it.</summary>
    public static TimeSpan SnapshotTimeout { get; set; } = TimeSpan.FromSeconds(10);

    [McpServerTool(Name = "get_chart_fills", ReadOnly = true)]
    [Description(
        "Returns the order fills and the current trade position for the chart's symbol and trade account, as Sierra Chart " +
        "shows them in the Trade Activity Log and Trade Positions window. Read-only: this server can never place, change, " +
        "or cancel orders. In Trade Simulation Mode only simulated fills and positions are returned. Fills are oldest first " +
        "(the most recent `maxFills`); times are chart-local. Fills load asynchronously after a chart reload, so a just-reloaded " +
        "chart may briefly report none.")]
    public static async Task<string> GetChartFills(
        AgentClient client,
        ILogger<ChartTradeAndImageTools> logger,
        [Description("Chart id from list_charts.")] string chartId,
        [Description("Most recent fills to return (1-10000, default 100).")] int maxFills = DefaultFills,
        CancellationToken cancellationToken = default)
    {
        try
        {
            if (string.IsNullOrWhiteSpace(chartId))
            {
                throw new ArgumentException("chartId is required; list_charts gives the ids.");
            }
            if (maxFills is < 1 or > MaxFills)
            {
                throw new ArgumentException($"maxFills must be between 1 and {MaxFills}.");
            }
            var result = await client.SendAsync("GET_FILLS",
                new JsonObject { ["chart"] = chartId, ["maxFills"] = maxFills }, cancellationToken).ConfigureAwait(false);
            return McpJson.Serialize(ToFillsResult(chartId, result));
        }
        catch (Exception ex) when (ex is AgentException or ArgumentException)
        {
            logger.LogWarning(ex, "get_chart_fills failed");
            return McpJson.Error(ex.Message);
        }
    }

    [McpServerTool(Name = "get_chart_snapshot", ReadOnly = true)]
    [Description(
        "Returns a PNG image of the chart as Sierra Chart draws it now, scaled down to at most `maxWidth` pixels wide. " +
        "The chart window is never resized. Works for hidden charts, but other windows overlapping the chart are not included.")]
    public static async Task<CallToolResult> GetChartSnapshot(
        AgentClient client,
        ILogger<ChartTradeAndImageTools> logger,
        [Description("Chart id from list_charts.")] string chartId,
        [Description("Largest image width in pixels (200-4000, default 1280); smaller charts are not enlarged.")] int maxWidth = DefaultMaxWidth,
        CancellationToken cancellationToken = default)
    {
        string? path = null;
        try
        {
            if (string.IsNullOrWhiteSpace(chartId))
            {
                throw new ArgumentException("chartId is required; list_charts gives the ids.");
            }
            if (maxWidth is < 200 or > 4000)
            {
                throw new ArgumentException("maxWidth must be between 200 and 4000.");
            }
            if (!OperatingSystem.IsWindows())
            {
                throw new ArgumentException("get_chart_snapshot needs Windows to scale the image.");
            }

            var result = await client.SendAsync("SNAPSHOT", new JsonObject { ["chart"] = chartId }, cancellationToken)
                .ConfigureAwait(false);
            path = result.GetProperty("path").GetString()!;
            var bytes = await ChartImage.WaitForFileAsync(path, SnapshotTimeout, TimeSpan.FromMilliseconds(100), cancellationToken)
                .ConfigureAwait(false);
            var png = ChartImage.Resize(bytes, maxWidth);

            return new CallToolResult
            {
                Content =
                [
                    new TextContentBlock
                    {
                        Text = McpJson.Serialize(new SnapshotResult(chartId, png.Width, png.Height, png.OriginalWidth, png.OriginalHeight))
                    },
                    ImageContentBlock.FromBytes(png.Bytes, "image/png"),
                ]
            };
        }
        catch (Exception ex) when (ex is AgentException or ArgumentException or TimeoutException or IOException or ExternalException)
        {
            logger.LogWarning(ex, "get_chart_snapshot failed");
            return new CallToolResult { Content = [new TextContentBlock { Text = McpJson.Error(ex.Message) }] };
        }
        finally
        {
            if (path is not null)
            {
                TryDelete(path, logger);
            }
        }
    }

    public static FillsResult ToFillsResult(string chartId, JsonElement result)
    {
        var fills = result.GetProperty("fills").EnumerateArray()
            .Select(f => new FillRow(
                f.GetProperty("index").GetInt32(),
                f.GetProperty("time").GetString()!,
                f.GetProperty("side").GetString()!,
                f.GetProperty("quantity").GetDouble(),
                f.GetProperty("price").GetDouble(),
                f.GetProperty("positionQuantity").GetDouble(),
                f.GetProperty("simulated").GetBoolean(),
                f.GetProperty("internalOrderId").GetInt64(),
                f.TryGetProperty("source", out var source) ? source.GetString() : null,
                f.TryGetProperty("note", out var note) ? note.GetString() : null))
            .ToList();

        PositionResult? position = null;
        if (result.GetProperty("position") is { ValueKind: JsonValueKind.Object } p)
        {
            position = new PositionResult(
                p.GetProperty("symbol").GetString()!,
                p.GetProperty("tradeAccount").GetString()!,
                p.GetProperty("quantity").GetDouble(),
                p.GetProperty("averagePrice").GetDouble(),
                p.GetProperty("openProfitLoss").GetDouble(),
                p.GetProperty("dailyProfitLoss").GetDouble(),
                NullableDouble(p.GetProperty("priceHighDuringPosition")),
                NullableDouble(p.GetProperty("priceLowDuringPosition")),
                p.TryGetProperty("lastFillTime", out var lastFill) ? lastFill.GetString() : null,
                p.GetProperty("workingOrdersExist").GetBoolean());
        }

        var fillCount = result.GetProperty("fillCount").GetInt32();
        var note = fillCount > fills.Count
            ? $"Showing the most recent {fills.Count} of {fillCount} fills; raise maxFills for more."
            : null;
        return new FillsResult(chartId, fillCount, fills, position, note);
    }

    private static double? NullableDouble(JsonElement value) =>
        value.ValueKind == JsonValueKind.Number ? value.GetDouble() : null;

    private static void TryDelete(string path, ILogger logger)
    {
        try
        {
            File.Delete(path);
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
        {
            logger.LogDebug(ex, "Could not delete snapshot {Path}", path);
        }
    }
}

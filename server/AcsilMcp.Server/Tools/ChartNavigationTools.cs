using System.ComponentModel;
using System.Text.Json;
using System.Text.Json.Nodes;
using Microsoft.Extensions.Logging;
using ModelContextProtocol.Server;

namespace AcsilMcp.Server.Tools;

public sealed record MoveResult(
    string ChartId,
    string RequestedTime,
    int TargetIndex,
    string TargetTime,
    bool OnScreen,
    VisibleRange? Visible,
    string? Note);

/// <summary>
/// move_chart_to_time (CP4): the server's only chart mutation. It scrolls the chart and changes
/// nothing else; see docs/safety.md "Allowed mutations".
/// </summary>
[McpServerToolType]
public sealed class ChartNavigationTools
{
    /// <summary>How many times to read the visible range after asking for the scroll.</summary>
    public static int VisibleChecks { get; set; } = 10;

    public static TimeSpan VisibleCheckInterval { get; set; } = TimeSpan.FromMilliseconds(100);

    [McpServerTool(Name = "move_chart_to_time", ReadOnly = false, Destructive = false, Idempotent = true, OpenWorld = false)]
    [Description(
        "Scrolls a chart so the bar at a chart-local time is the last bar on screen (at the chart's right edge), " +
        "as the user could with the scroll bar. " +
        "Changes nothing else: no data, settings, studies, drawings, or zoom. `time` is yyyy-MM-dd or " +
        "yyyy-MM-ddTHH:mm[:ss[.fff]] in the chart's time zone (see list_charts). A time picks the bar that contains it " +
        "(a time after the last bar picks the last bar); a date alone picks the last bar of that trading day, per the " +
        "chart's Session Times. Times before the first loaded bar are refused. Returns the bar and the visible range " +
        "after the scroll.")]
    public static async Task<string> MoveChartToTime(
        AgentClient client,
        ILogger<ChartNavigationTools> logger,
        [Description("Chart id from list_charts.")] string chartId,
        [Description("Chart-local date or date-time, for example \"2026-11-25\" or \"2026-11-25T09:30\".")] string time,
        CancellationToken cancellationToken = default)
    {
        try
        {
            if (string.IsNullOrWhiteSpace(chartId))
            {
                throw new ArgumentException("chartId is required; list_charts gives the ids.");
            }
            if (string.IsNullOrWhiteSpace(time))
            {
                throw new ArgumentException("time is required, for example \"2026-11-25T09:30\".");
            }

            var scroll = await client.SendAsync("SCROLL_TO", new JsonObject { ["chart"] = chartId, ["time"] = time.Trim() },
                cancellationToken).ConfigureAwait(false);
            var targetIndex = scroll.GetProperty("targetIndex").GetInt32();
            var targetTime = scroll.GetProperty("targetTime").GetString()!;

            // Sierra Chart scrolls after the agent's study call returns; read the visible range until it shows the bar.
            VisibleRange? visible = null;
            for (var check = 0; check < VisibleChecks; check++)
            {
                var summary = await client.SendAsync("GET_SUMMARY", new JsonObject { ["chart"] = chartId }, cancellationToken)
                    .ConfigureAwait(false);
                visible = ReadVisible(summary);
                if (Contains(visible, targetIndex))
                {
                    break;
                }
                await Task.Delay(VisibleCheckInterval, cancellationToken).ConfigureAwait(false);
            }

            var onScreen = Contains(visible, targetIndex);
            var note = onScreen
                ? null
                : "Sierra Chart did not show the bar within about a second; the chart may be hidden, or still scrolling.";
            return McpJson.Serialize(new MoveResult(chartId, time.Trim(), targetIndex, targetTime, onScreen, visible, note));
        }
        catch (Exception ex) when (ex is AgentException or ArgumentException)
        {
            logger.LogWarning(ex, "move_chart_to_time failed");
            return McpJson.Error(ex.Message);
        }
    }

    private static bool Contains(VisibleRange? visible, int index) =>
        visible is not null && visible.FirstIndex <= index && index <= visible.LastIndex;

    private static VisibleRange? ReadVisible(JsonElement summary)
    {
        if (!summary.TryGetProperty("visible", out var v))
        {
            return null;
        }
        var first = v.GetProperty("first").GetInt32();
        var last = v.GetProperty("last").GetInt32();
        return new VisibleRange(first, last, last - first + 1, v.GetProperty("firstTime").GetString()!, v.GetProperty("lastTime").GetString()!);
    }
}

using System.Reflection;

namespace AcsilMcp.Server;

public static class ServerInfo
{
    public const string Name = "acsil-mcp";

    /// <summary>The package version (csproj &lt;Version&gt;, or -p:Version from release.yml), without build metadata.</summary>
    public static string Version { get; } =
        typeof(ServerInfo).Assembly.GetCustomAttribute<AssemblyInformationalVersionAttribute>()?.InformationalVersion
            .Split('+')[0] ?? "0.0.0";

    /// <summary>
    /// Wire protocol version spoken with the AcsilMcp DLL. Must equal
    /// <c>acsilmcp::kProtocolVersion</c> in native/core/Version.h; bump both together.
    /// </summary>
    public const int ProtocolVersion = 4;

    /// <summary>
    /// Sent to MCP clients at initialization (McpServerOptions.ServerInstructions). Covers what
    /// the per-tool descriptions cannot: which tool to call first, keeping replies small, and
    /// traps that span tools. Keep it short; some clients truncate long instructions.
    /// </summary>
    public const string Instructions = """
        acsil-mcp reads the Sierra Chart charts open on this computer. It cannot trade.
        move_chart_to_time (scrolling) is the only tool that changes anything.

        Finding the chart
        - Call list_charts once and reuse the id. Match on symbol and barPeriod; if several
          charts match, ask which one.
        - A chart the user names but list_charts doesn't show lacks the "ACSIL MCP Chart Agent"
          study. Say so instead of guessing.

        "This chart", "what I'm looking at", "here"
        - Start with get_chart_summary. Its visible range, last bar and cursor (the bar under the
          mouse, with every study's value) often answer without fetching any bars.

        Keeping replies small
        - Order of preference: get_chart_summary, then lastBars or the visible range. Avoid
          visibleOnly=false on large charts.
        - Set maxBars to what the question needs (100-300 is enough to see shape). Merged rows lose
          intrabar detail; check barsMerged before quoting a high or low as exact.
        - Pass studyIds to get_chart_studies, using the ids from get_chart_summary.
        - For visual or pattern questions, get_chart_snapshot with maxWidth 800-1000 is cheaper than
          reasoning over thousands of bars.

        Reading values
        - Times are chart-local in the chart's timeZone; convert before comparing with other sources.
        - The last bar may still be forming. Study values are null there and before dataStartIndex,
          and a 0 may mean "no value".
        - Whether get_chart_fills returns simulated or real fills depends on Trade Simulation Mode;
          always say which ones you're reporting.

        Scrolling
        - move_chart_to_time changes the user's screen. Call it only when asked, or ask first.
          Afterwards, visibleOnly calls return the new range.

        Slow charts
        - A large lastUpdateAgeMs means the chart is hidden or Sierra Chart is busy. Tell the user
          rather than retrying.
        """;
}

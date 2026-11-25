using System.Text.Json;
using System.Text.Json.Nodes;
using AcsilMcp.Server.Tools;
using Microsoft.Extensions.Logging.Abstractions;
using Xunit;

namespace AcsilMcp.Server.Tests;

public class ChartNavigationToolsTests
{
    private const string ChartId = "MyChartbook.Cht#1";

    /// <summary>A fake agent whose visible range moves to the scroll target after <paramref name="lag"/> GET_SUMMARYs.</summary>
    private static FakeAgent ScrollingAgent(int targetIndex, int lag, List<string> commands)
    {
        var summaries = 0;
        return new FakeAgent(request =>
        {
            var cmd = request["cmd"]!.GetValue<string>();
            commands.Add(cmd);
            switch (cmd)
            {
                case "SCROLL_TO":
                    return FakeAgent.Ok(new JsonObject { ["targetIndex"] = targetIndex, ["targetTime"] = "2026-11-25T09:30:00" });
                case "GET_SUMMARY":
                    var moved = ++summaries > lag;
                    var first = moved ? targetIndex - 50 : 9000;
                    return FakeAgent.Ok(new JsonObject
                    {
                        ["barCount"] = 10000,
                        ["tickSize"] = 0.25,
                        ["visible"] = new JsonObject
                        {
                            ["first"] = first, ["last"] = first + 99, ["firstTime"] = $"t{first}", ["lastTime"] = $"t{first + 99}",
                        },
                        ["studies"] = new JsonArray(),
                    });
                default:
                    return null;
            }
        });
    }

    [Fact]
    public async Task MoveWaitsUntilTheBarIsOnScreen()
    {
        var commands = new List<string>();
        await using var agent = ScrollingAgent(targetIndex: 500, lag: 2, commands);
        await using var client = new AgentClient(new AgentClientOptions { Port = agent.Port }, NullLogger<AgentClient>.Instance);
        ChartNavigationTools.VisibleCheckInterval = TimeSpan.FromMilliseconds(1);

        var json = await ChartNavigationTools.MoveChartToTime(client, NullLogger<ChartNavigationTools>.Instance, ChartId,
            " 2026-11-25T09:30 ", TestContext.Current.CancellationToken);

        using var doc = JsonDocument.Parse(json);
        var root = doc.RootElement;
        Assert.True(root.GetProperty("onScreen").GetBoolean());
        Assert.Equal(500, root.GetProperty("targetIndex").GetInt32());
        Assert.Equal(450, root.GetProperty("visible").GetProperty("firstIndex").GetInt32());
        Assert.Equal("2026-11-25T09:30", root.GetProperty("requestedTime").GetString());
        Assert.Equal(["SCROLL_TO", "GET_SUMMARY", "GET_SUMMARY", "GET_SUMMARY"], commands.Where(c => c != "PING"));
    }

    [Fact]
    public async Task MoveReportsWhenTheChartDoesNotScroll()
    {
        var commands = new List<string>();
        await using var agent = ScrollingAgent(targetIndex: 500, lag: int.MaxValue, commands);
        await using var client = new AgentClient(new AgentClientOptions { Port = agent.Port }, NullLogger<AgentClient>.Instance);
        ChartNavigationTools.VisibleCheckInterval = TimeSpan.FromMilliseconds(1);

        var json = await ChartNavigationTools.MoveChartToTime(client, NullLogger<ChartNavigationTools>.Instance, ChartId,
            "2026-11-25", TestContext.Current.CancellationToken);

        using var doc = JsonDocument.Parse(json);
        Assert.False(doc.RootElement.GetProperty("onScreen").GetBoolean());
        Assert.Contains("did not show the bar", doc.RootElement.GetProperty("note").GetString());
        Assert.Equal(ChartNavigationTools.VisibleChecks, commands.Count(c => c == "GET_SUMMARY"));
    }

    [Fact]
    public async Task MovePassesDllErrorsThrough()
    {
        await using var agent = new FakeAgent(request =>
            request["cmd"]!.GetValue<string>() == "SCROLL_TO"
                ? new JsonObject { ["ok"] = false, ["error"] = "SCROLL_TO: 2020-01-01 is before the first loaded bar (2026-11-15T18:00:00)" }
                : null);
        await using var client = new AgentClient(new AgentClientOptions { Port = agent.Port }, NullLogger<AgentClient>.Instance);

        var json = await ChartNavigationTools.MoveChartToTime(client, NullLogger<ChartNavigationTools>.Instance, ChartId,
            "2020-01-01", TestContext.Current.CancellationToken);

        using var doc = JsonDocument.Parse(json);
        Assert.Contains("before the first loaded bar", doc.RootElement.GetProperty("error").GetString());
    }

    [Fact]
    public async Task MoveRequiresATime()
    {
        await using var client = new AgentClient(new AgentClientOptions { Port = 1 }, NullLogger<AgentClient>.Instance);

        var json = await ChartNavigationTools.MoveChartToTime(client, NullLogger<ChartNavigationTools>.Instance, ChartId, " ",
            TestContext.Current.CancellationToken);

        using var doc = JsonDocument.Parse(json);
        Assert.Contains("time is required", doc.RootElement.GetProperty("error").GetString());
    }
}

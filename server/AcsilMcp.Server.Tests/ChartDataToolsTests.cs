using System.Text.Json;
using System.Text.Json.Nodes;
using AcsilMcp.Server.Tools;
using Microsoft.Extensions.Logging.Abstractions;
using Xunit;

namespace AcsilMcp.Server.Tests;

public class ChartDataToolsTests
{
    private const string ChartId = "MyChartbook.Cht#1";

    /// <summary>A GET_BARS reply for bars first..last of a chart with barCount bars; close = 100 + index.</summary>
    private static JsonObject BarsReply(int barCount, int first, int last, bool truncated = false)
    {
        JsonArray Column(Func<int, JsonNode?> value) => new(Enumerable.Range(first, last - first + 1).Select(value).ToArray());
        return new JsonObject
        {
            ["barCount"] = barCount,
            ["first"] = first,
            ["last"] = last,
            ["truncated"] = truncated,
            ["time"] = Column(i => $"2026-11-25T09:{i / 60:00}:{i % 60:00}"),
            ["open"] = Column(i => 100.0 + i - 0.5),
            ["high"] = Column(i => 100.0 + i + 1),
            ["low"] = Column(i => 100.0 + i - 1),
            ["close"] = Column(i => 100.0 + i),
            ["volume"] = Column(i => 10.0),
            ["numTrades"] = Column(i => 2.0),
            ["bidVolume"] = Column(i => 4.0),
            ["askVolume"] = Column(i => 6.0),
        };
    }

    /// <summary>A GET_STUDIES reply with one study (id 4, data from bar 2) whose value is 50 + index, 0 before bar 2.</summary>
    private static JsonObject StudiesReply(int barCount, int first, int last)
    {
        var indexes = Enumerable.Range(first, last - first + 1).ToList();
        return new JsonObject
        {
            ["barCount"] = barCount,
            ["first"] = first,
            ["last"] = last,
            ["truncated"] = false,
            ["time"] = new JsonArray(indexes.Select(i => (JsonNode)$"t{i}").ToArray()),
            ["studies"] = new JsonArray(new JsonObject
            {
                ["id"] = 4,
                ["name"] = "Moving Average - Simple",
                ["hidden"] = false,
                ["dataStartIndex"] = 2,
                ["subgraphs"] = new JsonArray(new JsonObject
                {
                    ["index"] = 0,
                    ["name"] = "MA",
                    ["values"] = new JsonArray(indexes.Select(i => (JsonNode?)(i < 2 ? 0.0 : 50.0 + i)).ToArray()),
                }),
            }),
        };
    }

    private static JsonElement Element(JsonNode node) => JsonDocument.Parse(node.ToJsonString()).RootElement.Clone();

    [Theory]
    [InlineData(10, 3, new[] { 0, 3, 6 })]
    [InlineData(5, 10, new[] { 0, 1, 2, 3, 4 })]
    [InlineData(7, 2, new[] { 0, 3 })]
    public void BucketsAreContiguousAndCoverEveryBar(int count, int max, int[] starts)
    {
        var buckets = Downsample.Buckets(count, max);
        Assert.Equal(starts, buckets.Select(b => b.Start));
        Assert.Equal(count - 1, buckets[^1].End);
        Assert.Equal(count, buckets.Sum(b => b.Count));
    }

    [Fact]
    public void RangeArgumentsFollowTheDocumentedPrecedence()
    {
        Assert.False(ChartDataTools.RangeArguments(ChartId, true, null, null, null).ContainsKey("first"));

        var explicitRange = ChartDataTools.RangeArguments(ChartId, true, 5, 9, null);
        Assert.Equal(5, explicitRange["first"]!.GetValue<int>());
        Assert.Equal(9, explicitRange["last"]!.GetValue<int>());

        Assert.Equal(20, ChartDataTools.RangeArguments(ChartId, true, null, null, 20)["lastBars"]!.GetValue<int>());

        var all = ChartDataTools.RangeArguments(ChartId, false, null, null, null);
        Assert.Equal(0, all["first"]!.GetValue<int>());
        Assert.Equal(int.MaxValue, all["last"]!.GetValue<int>());

        Assert.Throws<ArgumentException>(() => ChartDataTools.RangeArguments(ChartId, true, 5, null, null));
        Assert.Throws<ArgumentException>(() => ChartDataTools.RangeArguments(ChartId, true, 5, 9, 3));
        Assert.Throws<ArgumentException>(() => ChartDataTools.RangeArguments(ChartId, true, 9, 5, null));
        Assert.Throws<ArgumentException>(() => ChartDataTools.RangeArguments(ChartId, true, null, null, 0));
        Assert.Throws<ArgumentException>(() => ChartDataTools.RangeArguments(" ", true, null, null, null));
    }

    [Fact]
    public void BarsPassThroughWhenWithinMaxBars()
    {
        var result = ChartDataTools.ToBarsResult(ChartId, Element(BarsReply(100, 10, 14)), maxBars: 1000, includeVolumeDetail: false);

        Assert.False(result.Downsampled);
        Assert.Null(result.Note);
        Assert.Equal(5, result.Bars.Count);
        Assert.Equal(10, result.Bars[0].Index);
        Assert.Equal(110, result.Bars[0].Close);
        Assert.Null(result.Bars[0].BarsMerged);
        Assert.Null(result.Bars[0].NumTrades);
    }

    [Fact]
    public void BarsMergeIntoBucketsKeepingHighsAndLows()
    {
        var result = ChartDataTools.ToBarsResult(ChartId, Element(BarsReply(100, 0, 9)), maxBars: 2, includeVolumeDetail: true);

        Assert.True(result.Downsampled);
        Assert.Equal(10, result.SourceBars);
        Assert.Equal(2, result.Bars.Count);
        var first = result.Bars[0]; // bars 0..4
        Assert.Equal(0, first.Index);
        Assert.Equal(99.5, first.Open);
        Assert.Equal(105, first.High);
        Assert.Equal(99, first.Low);
        Assert.Equal(104, first.Close);
        Assert.Equal(50, first.Volume);
        Assert.Equal(20, first.BidVolume);
        Assert.Equal(5, first.BarsMerged);
        Assert.Equal(5, result.Bars[1].Index);
        Assert.Contains("10 bars were reduced to 2 rows", result.Note);
    }

    [Fact]
    public void StudiesNullBeforeDataStartAndAtTheFormingBar()
    {
        var result = ChartDataTools.ToStudiesResult(ChartId, Element(StudiesReply(barCount: 6, first: 0, last: 5)), maxBars: 1000);

        var values = result.Studies[0].Subgraphs[0].Values;
        Assert.Equal(new double?[] { null, null, 52, 53, 54, null }, values);
        Assert.Equal(6, result.Time.Count);
    }

    [Fact]
    public void StudiesDownsampleToEachBucketsLastBar()
    {
        var result = ChartDataTools.ToStudiesResult(ChartId, Element(StudiesReply(barCount: 100, first: 10, last: 19)), maxBars: 2);

        Assert.True(result.Downsampled);
        Assert.Equal(new[] { "t14", "t19" }, result.Time);
        Assert.Equal(new double?[] { 64, 69 }, result.Studies[0].Subgraphs[0].Values);
    }

    [Fact]
    public async Task GetChartBarsSendsTheRangeAndShapesTheReply()
    {
        JsonObject? sent = null;
        await using var agent = new FakeAgent(request =>
        {
            if (request["cmd"]!.GetValue<string>() != "GET_BARS")
            {
                return null;
            }
            sent = request;
            return FakeAgent.Ok(BarsReply(100, 90, 99));
        });
        await using var client = new AgentClient(new AgentClientOptions { Port = agent.Port }, NullLogger<AgentClient>.Instance);

        var json = await ChartDataTools.GetChartBars(client, NullLogger<ChartDataTools>.Instance, ChartId, lastBars: 10,
            cancellationToken: TestContext.Current.CancellationToken);

        Assert.Equal(ChartId, sent!["chart"]!.GetValue<string>());
        Assert.Equal(10, sent["lastBars"]!.GetValue<int>());
        using var doc = JsonDocument.Parse(json);
        var bars = doc.RootElement.GetProperty("bars");
        Assert.Equal(10, bars.GetArrayLength());
        Assert.Equal(99, bars[9].GetProperty("index").GetInt32());
        Assert.False(bars[0].TryGetProperty("numTrades", out _));
    }

    [Fact]
    public async Task GetChartSummaryNamesTheChartsWhenTheIdIsUnknown()
    {
        await using var agent = new FakeAgent(request =>
            request["cmd"]!.GetValue<string>() == "LIST_CHARTS"
                ? FakeAgent.Ok(new JsonObject { ["charts"] = new JsonArray() })
                : null);
        await using var client = new AgentClient(new AgentClientOptions { Port = agent.Port }, NullLogger<AgentClient>.Instance);

        var json = await ChartDataTools.GetChartSummary(client, NullLogger<ChartDataTools>.Instance, "Nope#1",
            TestContext.Current.CancellationToken);

        using var doc = JsonDocument.Parse(json);
        Assert.Contains("No chart has the ACSIL MCP Chart Agent study", doc.RootElement.GetProperty("error").GetString());
    }

    [Fact]
    public async Task ToolArgumentErrorsComeBackAsErrorObjects()
    {
        await using var client = new AgentClient(new AgentClientOptions { Port = 1 }, NullLogger<AgentClient>.Instance);

        var json = await ChartDataTools.GetChartStudies(client, NullLogger<ChartDataTools>.Instance, ChartId, fromIndex: 3,
            cancellationToken: TestContext.Current.CancellationToken);

        using var doc = JsonDocument.Parse(json);
        Assert.Contains("both fromIndex and toIndex", doc.RootElement.GetProperty("error").GetString());
    }
}

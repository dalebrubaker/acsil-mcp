using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.Versioning;
using System.Text.Json;
using System.Text.Json.Nodes;
using AcsilMcp.Server.Tools;
using Microsoft.Extensions.Logging.Abstractions;
using ModelContextProtocol.Protocol;
using Xunit;

namespace AcsilMcp.Server.Tests;

// The image tests use System.Drawing; the server (and Sierra Chart) is Windows-only anyway.
[SupportedOSPlatform("windows")]
public class ChartTradeAndImageToolsTests
{
    private const string ChartId = "MyChartbook.Cht#1";

    private static JsonElement Element(JsonNode node) => JsonDocument.Parse(node.ToJsonString()).RootElement.Clone();

    private static JsonObject Fill(int index, string side) => new()
    {
        ["index"] = index,
        ["time"] = $"2026-11-25T09:30:0{index}",
        ["side"] = side,
        ["quantity"] = 1.0,
        ["price"] = 7065.25 + index,
        ["positionQuantity"] = side == "buy" ? 1.0 : 0.0,
        ["simulated"] = true,
        ["internalOrderId"] = 1000 + index,
    };

    private static byte[] MakePng(int width, int height)
    {
        using var bitmap = new Bitmap(width, height);
        using var stream = new MemoryStream();
        bitmap.Save(stream, ImageFormat.Png);
        return stream.ToArray();
    }

    [Fact]
    public void FillsMapTheDllReplyAndNoteWhenCut()
    {
        var reply = new JsonObject
        {
            ["fillCount"] = 7,
            ["fills"] = new JsonArray(Fill(5, "buy"), Fill(6, "sell")),
            ["position"] = new JsonObject
            {
                ["symbol"] = "[Sim]MESZ26-CME",
                ["tradeAccount"] = "Sim1",
                ["quantity"] = 0.0,
                ["averagePrice"] = 0.0,
                ["openProfitLoss"] = 0.0,
                ["dailyProfitLoss"] = 6.25,
                ["priceHighDuringPosition"] = null,
                ["priceLowDuringPosition"] = 7064.5,
                ["workingOrdersExist"] = false,
            },
        };

        var result = ChartTradeAndImageTools.ToFillsResult(ChartId, Element(reply));

        Assert.Equal(2, result.Fills.Count);
        Assert.Equal("sell", result.Fills[1].Side);
        Assert.Equal(7071.25, result.Fills[1].Price);
        Assert.Equal(6.25, result.Position!.DailyProfitLoss);
        Assert.Null(result.Position.LastFillTime);
        Assert.Null(result.Position.PriceHighDuringPosition);
        Assert.Equal(7064.5, result.Position.PriceLowDuringPosition);
        Assert.Contains("most recent 2 of 7", result.Note);
    }

    [Fact]
    public void FillsWithoutPositionMapToNull()
    {
        var reply = new JsonObject { ["fillCount"] = 0, ["fills"] = new JsonArray(), ["position"] = null };
        var result = ChartTradeAndImageTools.ToFillsResult(ChartId, Element(reply));
        Assert.Null(result.Position);
        Assert.Null(result.Note);
    }

    [Fact]
    public void ResizeScalesDownKeepingAspectAndNeverUp()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "System.Drawing needs Windows");

        var big = ChartImage.Resize(MakePng(2000, 1000), 1000);
        Assert.Equal((1000, 500), (big.Width, big.Height));
        Assert.Equal(2000, big.OriginalWidth);
        using (var decoded = Image.FromStream(new MemoryStream(big.Bytes)))
        {
            Assert.Equal(1000, decoded.Width);
        }

        var small = ChartImage.Resize(MakePng(800, 600), 1000);
        Assert.Equal((800, 600), (small.Width, small.Height));
    }

    [Fact]
    public async Task WaitForFileReturnsTheBytesOnceWrittenAndTimesOutOtherwise()
    {
        var path = Path.Combine(Path.GetTempPath(), $"acsil-mcp-test-{Guid.NewGuid():N}.png");
        try
        {
            var ct = TestContext.Current.CancellationToken;
            var writer = Task.Run(async () =>
            {
                await Task.Delay(150, ct);
                await File.WriteAllBytesAsync(path, [1, 2, 3], ct);
            }, ct);

            var bytes = await ChartImage.WaitForFileAsync(path, TimeSpan.FromSeconds(5), TimeSpan.FromMilliseconds(20), ct);
            await writer;
            Assert.Equal(new byte[] { 1, 2, 3 }, bytes);

            await Assert.ThrowsAsync<TimeoutException>(() =>
                ChartImage.WaitForFileAsync(path + ".missing", TimeSpan.FromMilliseconds(100), TimeSpan.FromMilliseconds(20), ct));
        }
        finally
        {
            File.Delete(path);
        }
    }

    [Fact]
    public async Task SnapshotReturnsTheScaledImageAndDeletesTheFile()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "System.Drawing needs Windows");

        var path = Path.Combine(Path.GetTempPath(), $"acsil-mcp-test-{Guid.NewGuid():N}.png");
        await using var agent = new FakeAgent(request =>
        {
            if (request["cmd"]!.GetValue<string>() != "SNAPSHOT")
            {
                return null;
            }
            // Sierra Chart writes the file after the study returns; do it a little later.
            _ = Task.Run(async () =>
            {
                await Task.Delay(100);
                await File.WriteAllBytesAsync(path, MakePng(1600, 900));
            });
            return FakeAgent.Ok(new JsonObject { ["path"] = path });
        });
        await using var client = new AgentClient(new AgentClientOptions { Port = agent.Port }, NullLogger<AgentClient>.Instance);

        var result = await ChartTradeAndImageTools.GetChartSnapshot(client, NullLogger<ChartTradeAndImageTools>.Instance, ChartId,
            maxWidth: 800, cancellationToken: TestContext.Current.CancellationToken);

        var image = Assert.IsType<ImageContentBlock>(result.Content[1]);
        Assert.Equal("image/png", image.MimeType);
        using var doc = JsonDocument.Parse(Assert.IsType<TextContentBlock>(result.Content[0]).Text);
        Assert.Equal(800, doc.RootElement.GetProperty("width").GetInt32());
        Assert.Equal(450, doc.RootElement.GetProperty("height").GetInt32());
        Assert.False(File.Exists(path));
    }

    [Fact]
    public async Task SnapshotRejectsBadWidthWithoutCallingTheDll()
    {
        await using var client = new AgentClient(new AgentClientOptions { Port = 1 }, NullLogger<AgentClient>.Instance);

        var result = await ChartTradeAndImageTools.GetChartSnapshot(client, NullLogger<ChartTradeAndImageTools>.Instance, ChartId,
            maxWidth: 50, cancellationToken: TestContext.Current.CancellationToken);

        var text = Assert.IsType<TextContentBlock>(Assert.Single(result.Content)).Text;
        Assert.Contains("maxWidth must be between", text);
    }

    [Fact]
    public void SummaryCarriesTheCursorBarAndItsStudyValues()
    {
        var chart = new ChartSummary(ChartId, "MyChartbook", 1, "MESZ26 1 Trades #1", "MESZ26-CME", "1 Trades", "EST", 10, null, null, 0, 0);
        var summary = new JsonObject
        {
            ["barCount"] = 10,
            ["tickSize"] = 0.25,
            ["cursor"] = new JsonObject { ["index"] = 4, ["time"] = "t4", ["yValue"] = 7065.5, ["beyondLastBar"] = false },
            ["studies"] = new JsonArray(),
        };
        var bars = new JsonObject
        {
            ["barCount"] = 10, ["first"] = 4, ["last"] = 4, ["truncated"] = false, ["time"] = new JsonArray("t4"),
            ["open"] = new JsonArray(7065.0), ["high"] = new JsonArray(7066.0), ["low"] = new JsonArray(7064.75),
            ["close"] = new JsonArray(7065.5), ["volume"] = new JsonArray(12.0), ["numTrades"] = new JsonArray(3.0),
            ["bidVolume"] = new JsonArray(5.0), ["askVolume"] = new JsonArray(7.0),
        };
        var studies = new JsonObject
        {
            ["barCount"] = 10, ["first"] = 4, ["last"] = 4, ["truncated"] = false, ["time"] = new JsonArray("t4"),
            ["studies"] = new JsonArray(new JsonObject
            {
                ["id"] = 4, ["name"] = "Moving Average - Simple", ["shortName"] = "SMA", ["hidden"] = false, ["dataStartIndex"] = 9,
                ["subgraphs"] = new JsonArray(new JsonObject { ["index"] = 0, ["name"] = "Avg", ["values"] = new JsonArray(0.0) }),
            }),
        };

        var result = ChartDataTools.ToSummaryResult(chart, Element(summary), Element(bars), Element(studies));

        Assert.Equal(4, result.Cursor!.Index);
        Assert.Equal(7065.5, result.Cursor.Bar!.Close);
        var value = Assert.Single(result.Cursor.StudyValues!);
        Assert.Equal("SMA", value.Study);
        Assert.Null(value.Value); // bar 4 is before the study's dataStartIndex
    }
}

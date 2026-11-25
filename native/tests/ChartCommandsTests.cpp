// ChartCommandsTests.cpp — Catch2 tests for core/ChartCommands.h against a fake chart.

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include "core/ChartCommands.h"

using namespace acsilmcp;
using Catch::Matchers::ContainsSubstring;

namespace
{
    // Bar i has close 100 + i * 0.25 and time 2026-11-25T09:30:<i>. Study 4 has one subgraph
    // whose value is the close minus 1, computed from bar 2 on.
    class FakeChart final : public ChartSource
    {
    public:
        int count = 10;
        int firstVisible = 3;
        int lastVisible = 7;

        int BarCount() const override { return count; }
        int FirstVisibleBar() const override { return firstVisible; }
        int LastVisibleBar() const override { return lastVisible; }
        double TickSize() const override { return 0.25; }

        std::string BarTime(int index) const override
        {
            return "2026-11-25T09:30:" + std::string(index < 10 ? "0" : "") + std::to_string(index);
        }

        float BaseValue(BaseArray array, int index) const override
        {
            const float close = 100.0f + index * 0.25f;
            switch (array)
            {
                case BaseArray::Open: return close - 0.25f;
                case BaseArray::High: return close + 0.5f;
                case BaseArray::Low: return close - 0.5f;
                case BaseArray::Close: return close;
                case BaseArray::Volume: return 10.0f + index;
                default: return 0.0f;
            }
        }

        std::vector<StudyInfo> Studies() override
        {
            StudyInfo ma;
            ma.id = 4;
            ma.name = "Moving Average - Simple";
            ma.shortName = "SMA";
            ma.dataStartIndex = 2;
            ma.subgraphs = {{0, "MA"}};

            StudyInfo volume;
            volume.id = 6;
            volume.name = "Volume";
            volume.hidden = true;
            volume.subgraphs = {{0, "Volume"}, {2, "Moving Average"}};
            return {ma, volume};
        }

        float SubgraphValue(int studyId, int subgraphIndex, int barIndex) override
        {
            if (studyId == 4 && subgraphIndex == 0)
            {
                return barIndex < 2 ? 0.0f : BaseValue(BaseArray::Close, barIndex) - 1.0f;
            }
            return studyId == 6 && subgraphIndex == 2 ? NAN : 1.0f;
        }

        // Fill i: buy 1 at 100 + i on even i, sell on odd i.
        int fillCount = 5;
        bool hasPosition = true;
        CursorInfo cursor;
        std::string snapshotPath = "C:\\Temp\\acsil-mcp\\A.Cht_1-1.png";
        bool snapshotFails = false;

        int FillCount() override { return fillCount; }

        bool Fill(int index, FillInfo& fill) override
        {
            if (index < 0 || index >= fillCount)
            {
                return false;
            }
            fill.time = BarTime(index);
            fill.side = index % 2 == 0 ? "buy" : "sell";
            fill.quantity = 1;
            fill.price = 100 + index;
            fill.positionQuantity = index % 2 == 0 ? 1 : 0;
            fill.simulated = true;
            fill.internalOrderId = 1000 + index;
            fill.source = index == 0 ? "Chart DOM" : "";
            return true;
        }

        bool Position(PositionInfo& position) override
        {
            if (!hasPosition)
            {
                return false;
            }
            position.symbol = "[Sim]MESZ26";
            position.tradeAccount = "Sim1";
            position.quantity = 1;
            position.averagePrice = 104;
            position.priceHighDuringPosition = 1.7976931348623157e308;  // Sierra Chart's "no value"
            position.priceLowDuringPosition = 103.5;
            return true;
        }

        CursorInfo Cursor() const override { return cursor; }

        // Bars are 2026-11-25 09:30:00 + i seconds; trading days other than the 25th have no bars.
        int scrolledTo = -1;

        BarLookup FindBar(const ChartTime& time) override
        {
            BarLookup lookup;
            if (time.year != 2026 || time.month != 11 || time.day < 25)
            {
                lookup.result = time.day < 25 || time.month < 11 ? BarLookup::Result::BeforeFirstBar
                                                                  : BarLookup::Result::NoBarsThatDay;
                return lookup;
            }
            if (time.day > 25)
            {
                lookup.result = BarLookup::Result::NoBarsThatDay;
                return lookup;
            }
            if (time.dateOnly)
            {
                lookup.index = count - 1;
                return lookup;
            }
            if (time.hour < 9 || (time.hour == 9 && time.minute < 30))
            {
                lookup.result = BarLookup::Result::BeforeFirstBar;
                return lookup;
            }
            lookup.index = time.hour == 9 && time.minute == 30 ? time.second : count + 100; // past the end
            return lookup;
        }

        void ScrollToBar(int index) override { scrolledTo = index; }

        std::string RequestSnapshot() override
        {
            if (snapshotFails)
            {
                throw std::runtime_error("no usable temp folder");
            }
            return snapshotPath;
        }
    };

    Json Run(ChartSource& chart, Json request)
    {
        return HandleChartCommand(chart, request);
    }
}

TEST_CASE("FloatJson keeps only the float's digits and nulls non-finite values", "[chart]")
{
    CHECK(FloatJson(7065.5f).dump() == "7065.5");
    CHECK(FloatJson(0.1f).dump() == "0.1");
    CHECK(FloatJson(1234.567f).dump() == "1234.567");
    CHECK(FloatJson(NAN).is_null());
    CHECK(FloatJson(INFINITY).is_null());
}

TEST_CASE("GET_SUMMARY reports the visible range, the last bar, and the studies", "[chart]")
{
    FakeChart chart;
    const Json reply = Run(chart, {{"cmd", "GET_SUMMARY"}});
    REQUIRE(reply["ok"] == true);
    const Json& result = reply["result"];

    CHECK(result["barCount"] == 10);
    CHECK(result["tickSize"] == 0.25);
    CHECK(result["visible"]["first"] == 3);
    CHECK(result["visible"]["last"] == 7);
    CHECK(result["visible"]["firstTime"] == "2026-11-25T09:30:03");
    CHECK(result["lastBar"]["index"] == 9);
    CHECK(result["lastBar"]["close"] == 102.25);

    REQUIRE(result["studies"].size() == 2);
    CHECK(result["studies"][0]["id"] == 4);
    CHECK(result["studies"][0]["shortName"] == "SMA");
    CHECK(result["studies"][0]["subgraphs"][0]["name"] == "MA");
    CHECK_FALSE(result["studies"][0]["subgraphs"][0].contains("values"));
    CHECK(result["studies"][1]["hidden"] == true);
    CHECK_FALSE(result["studies"][1].contains("shortName"));
}

TEST_CASE("GET_SUMMARY on an empty chart omits the visible range and last bar", "[chart]")
{
    FakeChart chart;
    chart.count = 0;
    const Json reply = Run(chart, {{"cmd", "GET_SUMMARY"}});
    REQUIRE(reply["ok"] == true);
    CHECK_FALSE(reply["result"].contains("visible"));
    CHECK_FALSE(reply["result"].contains("lastBar"));
}

TEST_CASE("GET_BARS defaults to the visible range", "[chart]")
{
    FakeChart chart;
    const Json reply = Run(chart, {{"cmd", "GET_BARS"}});
    REQUIRE(reply["ok"] == true);
    const Json& result = reply["result"];

    CHECK(result["first"] == 3);
    CHECK(result["last"] == 7);
    CHECK(result["truncated"] == false);
    REQUIRE(result["time"].size() == 5);
    CHECK(result["time"][0] == "2026-11-25T09:30:03");
    CHECK(result["close"][0] == 100.75);
    CHECK(result["high"][0] == 101.25);
    CHECK(result["volume"][4] == 17.0);
    CHECK(result["askVolume"].size() == 5);
}

TEST_CASE("GET_BARS takes first/last or lastBars and clamps to the loaded bars", "[chart]")
{
    FakeChart chart;

    Json reply = Run(chart, {{"cmd", "GET_BARS"}, {"first", -5}, {"last", 2}});
    REQUIRE(reply["ok"] == true);
    CHECK(reply["result"]["first"] == 0);
    CHECK(reply["result"]["last"] == 2);

    reply = Run(chart, {{"cmd", "GET_BARS"}, {"lastBars", 4}});
    REQUIRE(reply["ok"] == true);
    CHECK(reply["result"]["first"] == 6);
    CHECK(reply["result"]["last"] == 9);

    reply = Run(chart, {{"cmd", "GET_BARS"}, {"lastBars", 500}});
    CHECK(reply["result"]["first"] == 0);
}

TEST_CASE("GET_BARS keeps the most recent bars beyond the per-request cap", "[chart]")
{
    FakeChart chart;
    chart.count = kMaxBarsPerRequest + 100;
    const Json reply = Run(chart, {{"cmd", "GET_BARS"}, {"first", 0}, {"last", chart.count - 1}});
    REQUIRE(reply["ok"] == true);
    CHECK(reply["result"]["truncated"] == true);
    CHECK(reply["result"]["first"] == 100);
    CHECK(reply["result"]["last"] == chart.count - 1);
    CHECK(reply["result"]["close"].size() == static_cast<std::size_t>(kMaxBarsPerRequest));
}

TEST_CASE("GET_BARS rejects bad ranges", "[chart]")
{
    FakeChart chart;
    CHECK_THAT(Run(chart, {{"cmd", "GET_BARS"}, {"first", 2}})["error"].get<std::string>(),
               ContainsSubstring("both \"first\" and \"last\""));
    CHECK_THAT(Run(chart, {{"cmd", "GET_BARS"}, {"first", 5}, {"last", 2}})["error"].get<std::string>(),
               ContainsSubstring("must not be greater"));
    CHECK_THAT(Run(chart, {{"cmd", "GET_BARS"}, {"lastBars", 0}})["error"].get<std::string>(),
               ContainsSubstring("at least 1"));
    CHECK_THAT(Run(chart, {{"cmd", "GET_BARS"}, {"first", "a"}, {"last", 2}})["error"].get<std::string>(),
               ContainsSubstring("must be an integer"));

    chart.count = 0;
    CHECK_THAT(Run(chart, {{"cmd", "GET_BARS"}})["error"].get<std::string>(), ContainsSubstring("no bars"));
}

TEST_CASE("GET_STUDIES returns raw subgraph values with the data start index", "[chart]")
{
    FakeChart chart;
    const Json reply = Run(chart, {{"cmd", "GET_STUDIES"}, {"first", 0}, {"last", 3}});
    REQUIRE(reply["ok"] == true);
    const Json& result = reply["result"];

    CHECK(result["time"].size() == 4);
    REQUIRE(result["studies"].size() == 2);
    const Json& ma = result["studies"][0];
    CHECK(ma["dataStartIndex"] == 2);
    CHECK(ma["subgraphs"][0]["values"] == Json::array({0.0, 0.0, 99.5, 99.75}));

    const Json& volume = result["studies"][1];
    CHECK(volume["subgraphs"][1]["index"] == 2);
    CHECK(volume["subgraphs"][1]["values"][0].is_null()); // NaN
}

TEST_CASE("GET_STUDIES filters by study id and rejects unknown ids", "[chart]")
{
    FakeChart chart;
    Json reply = Run(chart, {{"cmd", "GET_STUDIES"}, {"studies", Json::array({6})}});
    REQUIRE(reply["ok"] == true);
    REQUIRE(reply["result"]["studies"].size() == 1);
    CHECK(reply["result"]["studies"][0]["id"] == 6);

    reply = Run(chart, {{"cmd", "GET_STUDIES"}, {"studies", Json::array({99})}});
    CHECK_THAT(reply["error"].get<std::string>(), ContainsSubstring("no study with id 99"));

    reply = Run(chart, {{"cmd", "GET_STUDIES"}, {"studies", "4"}});
    CHECK_THAT(reply["error"].get<std::string>(), ContainsSubstring("array of study ids"));
}

TEST_CASE("GET_SUMMARY reports the cursor only once it is known", "[chart]")
{
    FakeChart chart;
    CHECK_FALSE(Run(chart, {{"cmd", "GET_SUMMARY"}})["result"].contains("cursor"));

    chart.cursor = CursorInfo{true, 4, 101.25};
    Json cursor = Run(chart, {{"cmd", "GET_SUMMARY"}})["result"]["cursor"];
    CHECK(cursor["index"] == 4);
    CHECK(cursor["yValue"] == 101.25);
    CHECK(cursor["time"] == "2026-11-25T09:30:04");
    CHECK(cursor["beyondLastBar"] == false);

    chart.cursor.index = 12; // fill space right of the last bar
    cursor = Run(chart, {{"cmd", "GET_SUMMARY"}})["result"]["cursor"];
    CHECK(cursor["beyondLastBar"] == true);
    CHECK_FALSE(cursor.contains("time"));
}

TEST_CASE("GET_FILLS returns the most recent fills and the position", "[chart]")
{
    FakeChart chart;
    Json reply = Run(chart, {{"cmd", "GET_FILLS"}, {"maxFills", 2}});
    REQUIRE(reply["ok"] == true);
    const Json& result = reply["result"];
    CHECK(result["fillCount"] == 5);
    REQUIRE(result["fills"].size() == 2);
    CHECK(result["fills"][0]["index"] == 3);
    CHECK(result["fills"][0]["side"] == "sell");
    CHECK(result["fills"][1]["price"] == 104.0);
    CHECK(result["fills"][1]["simulated"] == true);
    CHECK_FALSE(result["fills"][1].contains("source"));
    CHECK(result["position"]["quantity"] == 1.0);
    CHECK(result["position"]["tradeAccount"] == "Sim1");
    CHECK_FALSE(result["position"].contains("lastFillTime"));
    CHECK(result["position"]["priceHighDuringPosition"].is_null());
    CHECK(result["position"]["priceLowDuringPosition"] == 103.5);

    reply = Run(chart, {{"cmd", "GET_FILLS"}});
    CHECK(reply["result"]["fills"].size() == 5);
    CHECK(reply["result"]["fills"][0]["source"] == "Chart DOM");

    chart.hasPosition = false;
    chart.fillCount = 0;
    reply = Run(chart, {{"cmd", "GET_FILLS"}});
    CHECK(reply["result"]["fills"].empty());
    CHECK(reply["result"]["position"].is_null());

    CHECK_THAT(Run(chart, {{"cmd", "GET_FILLS"}, {"maxFills", 0}})["error"].get<std::string>(),
               ContainsSubstring("between 1 and"));
}

TEST_CASE("SNAPSHOT returns the path the agent chose, or an error", "[chart]")
{
    FakeChart chart;
    Json reply = Run(chart, {{"cmd", "SNAPSHOT"}});
    REQUIRE(reply["ok"] == true);
    CHECK(reply["result"]["path"] == chart.snapshotPath);

    chart.snapshotFails = true;
    reply = Run(chart, {{"cmd", "SNAPSHOT"}});
    CHECK_THAT(reply["error"].get<std::string>(), ContainsSubstring("cannot save a chart image: no usable temp folder"));
}

TEST_CASE("SnapshotFileName keeps only safe characters", "[chart]")
{
    CHECK(SnapshotFileName("MyChartbook.Cht#1", 7) == "MyChartbook.Cht_1-7.png");
    CHECK(SnapshotFileName("..\\..\\x/y:z", 1) == ".._.._x_y_z-1.png");
}

TEST_CASE("ParseChartTime accepts dates and times down to milliseconds", "[chart]")
{
    auto t = ParseChartTime("2026-11-25");
    REQUIRE(t);
    CHECK(t->dateOnly);
    CHECK(t->day == 25);

    t = ParseChartTime("2026-11-25T09:30");
    REQUIRE(t);
    CHECK_FALSE(t->dateOnly);
    CHECK(t->minute == 30);
    CHECK(t->second == 0);

    t = ParseChartTime("2026-11-25 09:30:05.5");
    REQUIRE(t);
    CHECK(t->second == 5);
    CHECK(t->millisecond == 500);

    t = ParseChartTime("2024-02-29T23:59:59.123");
    REQUIRE(t);
    CHECK(t->millisecond == 123);

    for (const char* bad : {"", "2026-11-25T", "2026-13-01", "2026-02-29", "2026-11-31", "2026-11-25T24:00",
                            "2026-11-25T09:60", "2026-11-25T09:30:05.1234", "25/11/2026", "2026-11-25Z"})
    {
        INFO(bad);
        CHECK_FALSE(ParseChartTime(bad));
    }
}

TEST_CASE("SCROLL_TO scrolls to the bar that contains the time", "[chart]")
{
    FakeChart chart;
    Json reply = Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "2026-11-25T09:30:04"}});
    REQUIRE(reply["ok"] == true);
    CHECK(reply["result"]["targetIndex"] == 4);
    CHECK(reply["result"]["targetTime"] == "2026-11-25T09:30:04");
    CHECK(chart.scrolledTo == 4);

    // After the last bar: the last bar.
    reply = Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "2026-11-25T16:00"}});
    CHECK(reply["result"]["targetIndex"] == 9);

    // Date only: the trading day's last bar.
    reply = Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "2026-11-25"}});
    CHECK(reply["result"]["targetIndex"] == 9);
}

TEST_CASE("SCROLL_TO refuses times it cannot place and does not scroll", "[chart]")
{
    FakeChart chart;
    CHECK_THAT(Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "2026-11-25T09:00"}})["error"].get<std::string>(),
               ContainsSubstring("before the first loaded bar (2026-11-25T09:30:00)"));
    CHECK_THAT(Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "2026-11-26"}})["error"].get<std::string>(),
               ContainsSubstring("no bars are loaded for trading day 2026-11-26"));
    CHECK_THAT(Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "yesterday"}})["error"].get<std::string>(),
               ContainsSubstring("is not a valid time"));
    CHECK_THAT(Run(chart, {{"cmd", "SCROLL_TO"}})["error"].get<std::string>(), ContainsSubstring("\"time\" must be"));
    CHECK(chart.scrolledTo == -1);

    chart.count = 0;
    CHECK_THAT(Run(chart, {{"cmd", "SCROLL_TO"}, {"time", "2026-11-25"}})["error"].get<std::string>(),
               ContainsSubstring("no bars"));
}

TEST_CASE("Unknown chart commands are errors", "[chart]")
{
    FakeChart chart;
    CHECK_THAT(Run(chart, {{"cmd", "SCROLL"}})["error"].get<std::string>(), ContainsSubstring("unknown chart command SCROLL"));
}

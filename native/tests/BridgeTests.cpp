// BridgeTests.cpp — Catch2 tests for core/Bridge.h: listener lifetime and the port-conflict message.

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include <string>

#include "core/Bridge.h"

using namespace acsilmcp;
using Catch::Matchers::ContainsSubstring;

namespace
{
    ChartInfo MakeChart(const std::string& chartbook, int number)
    {
        ChartInfo info;
        info.chartbook = chartbook;
        info.chartNumber = number;
        info.id = chartbook + "#" + std::to_string(number);
        return info;
    }

    BridgeSettings EphemeralPort()
    {
        BridgeSettings settings;
        settings.port = 0;
        return settings;
    }
}

TEST_CASE("Bridge reports no port conflict when not running or on the same port")
{
    Bridge bridge;
    REQUIRE(bridge.PortConflictMessage("A.Cht#1", 22921).empty());

    REQUIRE(bridge.AddOrUpdateAgent(MakeChart("A.Cht", 1), 1, EphemeralPort()));
    const auto port = bridge.Port();
    REQUIRE(port != 0);
    REQUIRE(bridge.PortConflictMessage("A.Cht#1", port).empty());

    bridge.RemoveAgent("A.Cht#1", 1);
    REQUIRE(bridge.Port() == 0);
}

TEST_CASE("Bridge port conflict names the starter and the other agents holding the listener")
{
    Bridge bridge;
    REQUIRE(bridge.AddOrUpdateAgent(MakeChart("Scans.Cht", 2), 7, EphemeralPort()));
    REQUIRE(bridge.AddOrUpdateAgent(MakeChart("MyChartbook.Cht", 1), 1, EphemeralPort()));
    const auto port = std::to_string(bridge.Port());

    const auto message = bridge.PortConflictMessage("MyChartbook.Cht#1", 1);
    CHECK_THAT(message, ContainsSubstring("listens on port " + port));
    CHECK_THAT(message, ContainsSubstring("started by the agent on Scans.Cht#2"));
    CHECK_THAT(message, ContainsSubstring("not this agent's Port 1."));
    CHECK_THAT(message, ContainsSubstring("Agents on other charts keep it open: Scans.Cht#2."));
    CHECK_THAT(message, !ContainsSubstring("open: MyChartbook"));

    bridge.RemoveAgent("MyChartbook.Cht#1", 1);
    bridge.RemoveAgent("Scans.Cht#2", 7);
}

TEST_CASE("Bridge port conflict for the only agent says to remove and re-add the study")
{
    Bridge bridge;
    REQUIRE(bridge.AddOrUpdateAgent(MakeChart("A.Cht", 1), 1, EphemeralPort()));

    // The study's Port input was edited after the listener started.
    const auto message = bridge.PortConflictMessage("A.Cht#1", 1);
    CHECK_THAT(message, ContainsSubstring("started by the agent on A.Cht#1"));
    CHECK_THAT(message, ContainsSubstring("remove this study, apply, and add it again"));
    CHECK_THAT(message, !ContainsSubstring("other charts"));

    bridge.RemoveAgent("A.Cht#1", 1);
}

TEST_CASE("Bridge restarts on the new agent's port after the last agent leaves")
{
    Bridge bridge;
    REQUIRE(bridge.AddOrUpdateAgent(MakeChart("A.Cht", 1), 1, EphemeralPort()));
    bridge.RemoveAgent("A.Cht#1", 1);
    REQUIRE(bridge.Port() == 0);

    REQUIRE(bridge.AddOrUpdateAgent(MakeChart("B.Cht", 3), 2, EphemeralPort()));
    REQUIRE(bridge.Port() != 0);
    REQUIRE(bridge.PortConflictMessage("B.Cht#3", bridge.Port()).empty());

    const auto logs = bridge.TakeLogs();
    REQUIRE(logs.size() == 3);
    CHECK_THAT(logs[0], ContainsSubstring("started by the agent on A.Cht#1"));
    CHECK_THAT(logs[1], ContainsSubstring("stopped (no agents left)"));
    CHECK_THAT(logs[2], ContainsSubstring("started by the agent on B.Cht#3"));

    bridge.RemoveAgent("B.Cht#3", 2);
}

TEST_CASE("AgentRegistry Ids lists every agent, sorted")
{
    AgentRegistry registry;
    REQUIRE(registry.Upsert(MakeChart("B.Cht", 1), 1));
    REQUIRE(registry.Upsert(MakeChart("A.Cht", 2), 2));
    REQUIRE(registry.Ids() == std::vector<std::string>{"A.Cht#2", "B.Cht#1"});
}

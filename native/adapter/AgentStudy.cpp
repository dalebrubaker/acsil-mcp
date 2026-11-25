// AgentStudy.cpp — "ACSIL MCP Chart Agent" study.
//
// Add one instance to each chart that the acsil-mcp server may see. Charts without an agent are
// invisible to the assistant. The agent reads its own chart and never trades: see docs/safety.md.
//
// On every call (UpdateAlways) the agent refreshes its chart's ChartInfo in the process-wide
// Bridge, answers the requests queued for its chart, and flushes bridge messages to the SC log.
// The first agent starts the loopback server; the last one to be removed stops it.

#include "sierrachart.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <map>
#include <memory>
#include <string>

#include "core/Bridge.h"
#include "core/ChartCommands.h"

namespace
{
    using acsilmcp::BaseArray;
    using acsilmcp::Bridge;
    using acsilmcp::ChartInfo;
    using acsilmcp::Json;
    using acsilmcp::StudyInfo;

    constexpr int kStateKey = 1;

    struct AgentState
    {
        std::string chartId;
        bool registered = false;
        bool duplicateReported = false;
        std::string reportedPortConflict; // last port-conflict message logged, to log each change once
    };

    // Chart-local wall-clock time; milliseconds are added only when nonzero (tick and trade charts).
    std::string FormatDateTime(const SCDateTime& dateTime)
    {
        int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0, millisecond = 0;
        dateTime.GetDateTimeYMDHMS_MS(year, month, day, hour, minute, second, millisecond);
        char text[40];
        if (millisecond != 0)
        {
            snprintf(text, sizeof(text), "%04d-%02d-%02dT%02d:%02d:%02d.%03d", year, month, day, hour, minute, second, millisecond);
        }
        else
        {
            snprintf(text, sizeof(text), "%04d-%02d-%02dT%02d:%02d:%02d", year, month, day, hour, minute, second);
        }
        return text;
    }

    // The agent's own chart, read through `sc`. Lives for one request on the Sierra Chart thread.
    class ScChartSource final : public acsilmcp::ChartSource
    {
    public:
        explicit ScChartSource(SCStudyInterfaceRef sc) : sc_(sc) {}

        int BarCount() const override { return sc_.ArraySize; }
        int FirstVisibleBar() const override { return sc_.IndexOfFirstVisibleBar; }
        int LastVisibleBar() const override { return sc_.IndexOfLastVisibleBar; }
        double TickSize() const override { return sc_.TickSize; }

        std::string BarTime(int index) const override { return FormatDateTime(sc_.BaseDateTimeIn[index]); }

        float BaseValue(BaseArray array, int index) const override
        {
            SCFloatArrayRef values = sc_.BaseData[ToScArray(array)];
            return index >= 0 && index < values.GetArraySize() ? values[index] : NAN;
        }

        std::vector<StudyInfo> Studies() override
        {
            std::vector<StudyInfo> studies;
            const int chart = sc_.ChartNumber;
            const int count = sc_.GetStudyCount(chart);
            for (int studyIndex = 1; studyIndex <= count; ++studyIndex)
            {
                const int id = sc_.GetStudyIDByIndex(chart, studyIndex);
                if (id <= 0 || id == sc_.StudyGraphInstanceID)
                {
                    continue;
                }

                StudyInfo study;
                study.id = id;
                study.name = sc_.GetStudyNameFromChart(chart, id).GetChars();
                SCString shortName;
                sc_.GetChartStudyShortName(chart, id, shortName);
                study.shortName = shortName.GetChars();
                study.hidden = sc_.GetStudyVisibilityState(id) == 0;
                study.dataStartIndex = sc_.GetStudyDataStartIndexFromChartUsingID(chart, static_cast<unsigned int>(id));

                SCGraphData& data = GraphData(id);
                for (int subgraph = 0; subgraph < SC_SUBGRAPHS_AVAILABLE; ++subgraph)
                {
                    if (data[subgraph].GetArraySize() == 0)
                    {
                        continue;
                    }
                    SCString name;
                    sc_.GetStudySubgraphNameFromChart(chart, id, subgraph, name);
                    if (name.GetLength() > 0)
                    {
                        study.subgraphs.push_back({subgraph, name.GetChars()});
                    }
                }
                studies.push_back(std::move(study));
            }
            return studies;
        }

        float SubgraphValue(int studyId, int subgraphIndex, int barIndex) override
        {
            if (subgraphIndex < 0 || subgraphIndex >= SC_SUBGRAPHS_AVAILABLE)
            {
                return NAN;
            }
            SCFloatArrayRef values = GraphData(studyId)[subgraphIndex];
            return barIndex >= 0 && barIndex < values.GetArraySize() ? values[barIndex] : NAN;
        }

    private:
        static int ToScArray(BaseArray array)
        {
            switch (array)
            {
                case BaseArray::Open: return SC_OPEN;
                case BaseArray::High: return SC_HIGH;
                case BaseArray::Low: return SC_LOW;
                case BaseArray::Close: return SC_LAST;
                case BaseArray::Volume: return SC_VOLUME;
                case BaseArray::NumTrades: return SC_NUM_TRADES;
                case BaseArray::BidVolume: return SC_BIDVOL;
                case BaseArray::AskVolume: return SC_ASKVOL;
            }
            return SC_LAST;
        }

        // All subgraph arrays of one study on this chart, fetched once per request.
        SCGraphData& GraphData(int studyId)
        {
            auto& slot = graphData_[studyId];
            if (!slot)
            {
                slot = std::make_unique<SCGraphData>();
                sc_.GetStudyArraysFromChartUsingID(sc_.ChartNumber, studyId, *slot);
            }
            return *slot;
        }

        SCStudyInterfaceRef sc_;
        std::map<int, std::unique_ptr<SCGraphData>> graphData_;
    };

    ChartInfo ReadChartInfo(SCStudyInterfaceRef sc)
    {
        ChartInfo info;
        info.chartbook = sc.ChartbookName().GetChars();
        info.chartNumber = sc.ChartNumber;
        info.id = info.chartbook + "#" + std::to_string(sc.ChartNumber);
        info.name = sc.GetChartName(sc.ChartNumber).GetChars();
        info.symbol = sc.Symbol.GetChars();
        info.timeZone = sc.GetChartTimeZone(sc.ChartNumber).GetChars();

        n_ACSIL::s_BarPeriod period;
        sc.GetBarPeriodParameters(period);
        info.chartDataType = period.ChartDataType;
        info.barPeriodType = period.IntradayChartBarPeriodType;
        info.barPeriodParam1 = period.IntradayChartBarPeriodParameter1;

        info.barCount = sc.ArraySize;
        if (sc.ArraySize > 0)
        {
            info.firstBarTime = FormatDateTime(sc.BaseDateTimeIn[0]);
            info.lastBarTime = FormatDateTime(sc.BaseDateTimeIn[sc.ArraySize - 1]);
        }
        return info;
    }

    // Answers one request routed to this chart (GET_SUMMARY, GET_BARS, GET_STUDIES).
    Json HandleChartRequest(SCStudyInterfaceRef sc, const Json& request)
    {
        ScChartSource source(sc);
        return acsilmcp::HandleChartCommand(source, request);
    }

    void FlushLogs(SCStudyInterfaceRef sc)
    {
        for (const auto& message : Bridge::Instance().TakeLogs())
        {
            sc.AddMessageToLog(message.c_str(), 0);
        }
    }

    void Run(SCStudyInterfaceRef sc)
    {
        SCInputRef portInput = sc.Input[0];
        SCInputRef timeoutInput = sc.Input[1];

        if (sc.SetDefaults)
        {
            sc.GraphName = "ACSIL MCP Chart Agent";
            sc.StudyDescription = "Exposes this chart to the acsil-mcp MCP server (read-only, never trades).";
            sc.AutoLoop = 0;
            sc.GraphRegion = 0;
            sc.UpdateAlways = 1;

            portInput.Name = "Port (127.0.0.1)";
            portInput.SetInt(22921);
            portInput.SetIntLimits(1024, 65535);
            portInput.SetDescription("Loopback port the acsil-mcp server connects to. The first agent to start sets it for all charts.");

            timeoutInput.Name = "Chart Request Timeout (ms)";
            timeoutInput.SetInt(5000);
            timeoutInput.SetIntLimits(100, 60000);
            timeoutInput.SetDescription("How long a request waits for a chart's agent to answer.");
            return;
        }

        auto* state = static_cast<AgentState*>(sc.GetPersistentPointer(kStateKey));

        if (sc.LastCallToFunction)
        {
            if (state != nullptr)
            {
                if (state->registered)
                {
                    Bridge::Instance().RemoveAgent(state->chartId, sc.StudyGraphInstanceID);
                }
                delete state;
                sc.SetPersistentPointer(kStateKey, nullptr);
            }
            FlushLogs(sc);
            return;
        }

        if (state == nullptr)
        {
            state = new AgentState();
            sc.SetPersistentPointer(kStateKey, state);
        }

        const ChartInfo info = ReadChartInfo(sc);
        auto& bridge = Bridge::Instance();

        // A renamed chartbook changes the chart id: leave under the old id first.
        if (state->registered && state->chartId != info.id)
        {
            bridge.RemoveAgent(state->chartId, sc.StudyGraphInstanceID);
            state->registered = false;
        }

        acsilmcp::BridgeSettings settings;
        settings.port = static_cast<std::uint16_t>(portInput.GetInt());
        settings.chartTimeout = std::chrono::milliseconds(timeoutInput.GetInt());

        state->registered = bridge.AddOrUpdateAgent(info, sc.StudyGraphInstanceID, settings);
        state->chartId = info.id;

        if (!state->registered)
        {
            if (!state->duplicateReported)
            {
                sc.AddMessageToLog("acsil-mcp: this chart already has an ACSIL MCP Chart Agent; this one is inactive.", 1);
                state->duplicateReported = true;
            }
            FlushLogs(sc);
            return;
        }

        const std::string conflict = bridge.PortConflictMessage(info.id, settings.port);
        if (conflict != state->reportedPortConflict)
        {
            if (!conflict.empty())
            {
                sc.AddMessageToLog(conflict.c_str(), 0);
            }
            state->reportedPortConflict = conflict;
        }

        bridge.Registry().Drain(info.id, [&sc](const Json& request) { return HandleChartRequest(sc, request); });
        FlushLogs(sc);
    }
}

SCSFExport scsf_AcsilMcpChartAgent(SCStudyInterfaceRef sc)
{
    try
    {
        Run(sc);
    }
    catch (const std::exception& ex)
    {
        sc.AddMessageToLog((std::string("acsil-mcp: agent error: ") + ex.what()).c_str(), 1);
    }
}

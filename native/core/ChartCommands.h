// ChartCommands.h — the chart-routed commands of docs/protocol.md: GET_SUMMARY, GET_BARS, GET_STUDIES.
//
// The agent study answers these on the Sierra Chart thread. It wraps its `sc` in a ChartSource and
// calls HandleChartCommand; everything else (range selection, the per-request cap, JSON shaping)
// lives here so it is unit-tested without Sierra Chart. Replies carry raw values: the server applies
// downsampling and the null rules.

#pragma once

#include <string>
#include <vector>

#include "core/AgentRegistry.h"

namespace acsilmcp
{
    // Largest number of bars one GET_BARS or GET_STUDIES reply carries.
    inline constexpr int kMaxBarsPerRequest = 50000;

    enum class BaseArray
    {
        Open,
        High,
        Low,
        Close,
        Volume,
        NumTrades,
        BidVolume,
        AskVolume,
    };

    struct SubgraphInfo
    {
        int index = 0;
        std::string name;
    };

    struct StudyInfo
    {
        int id = 0;               // sc.StudyGraphInstanceID, stable for the study's life on the chart
        std::string name;
        std::string shortName;    // empty when not set
        bool hidden = false;
        int dataStartIndex = 0;   // values before this index were never computed
        std::vector<SubgraphInfo> subgraphs; // only subgraphs that have a name and data
    };

    // Read access to the agent's own chart. Implemented by the adapter over `sc`, and by fakes in tests.
    class ChartSource
    {
    public:
        virtual ~ChartSource() = default;

        virtual int BarCount() const = 0;
        virtual int FirstVisibleBar() const = 0;
        virtual int LastVisibleBar() const = 0;
        virtual double TickSize() const = 0;

        // Chart-local "yyyy-MM-ddTHH:mm:ss", with ".fff" when the time has milliseconds.
        virtual std::string BarTime(int index) const = 0;
        virtual float BaseValue(BaseArray array, int index) const = 0;

        // Every study on the chart except the agent itself, in Studies to Graph order.
        virtual std::vector<StudyInfo> Studies() = 0;

        // Value of one subgraph of a study from Studies(); NaN when the index is out of range.
        virtual float SubgraphValue(int studyId, int subgraphIndex, int barIndex) = 0;
    };

    // Answers one chart-routed request. Unknown commands and bad arguments become error replies.
    Json HandleChartCommand(ChartSource& source, const Json& request);

    // A float as JSON with no more digits than the float holds (7065.5, not 7065.5000000001),
    // or null when it is not finite.
    Json FloatJson(float value);
}

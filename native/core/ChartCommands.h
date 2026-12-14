// ChartCommands.h — the chart-routed commands of docs/protocol.md: GET_SUMMARY, GET_BARS, GET_STUDIES,
// GET_FILLS, SNAPSHOT, SCROLL_TO.
//
// The agent study answers these on the Sierra Chart thread. It wraps its `sc` in a ChartSource and
// calls HandleChartCommand; everything else (range selection, the per-request cap, JSON shaping)
// lives here so it is unit-tested without Sierra Chart. Replies carry raw values: the server applies
// downsampling and the null rules.

#pragma once

#include <cstdint>
#include <optional>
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

    // Default and largest number of fills one GET_FILLS reply carries (the most recent ones).
    inline constexpr int kDefaultFills = 100;
    inline constexpr int kMaxFills = 10000;

    struct FillInfo
    {
        std::string time;        // chart-local, like BarTime
        std::string side;        // "buy", "sell", or "" when undefined
        double quantity = 0;
        double price = 0;
        double positionQuantity = 0; // the trade position right after this fill
        bool simulated = false;
        std::uint64_t internalOrderId = 0; // t_InternalOrderIDType is 64-bit from SC_DLL_VERSION 2989
        std::string source;      // OrderActionSource
        std::string note;
    };

    struct PositionInfo
    {
        std::string symbol;
        std::string tradeAccount;
        double quantity = 0;
        double averagePrice = 0;
        double openProfitLoss = 0;
        double dailyProfitLoss = 0;
        double priceHighDuringPosition = 0;
        double priceLowDuringPosition = 0;
        std::string lastFillTime; // empty when there is none
        bool workingOrdersExist = false;
    };

    struct CursorInfo
    {
        bool known = false;  // false until the pointer has moved over the chart with cursor tracking on
        int index = 0;       // may be past the last bar (the fill space on the right)
        double yValue = 0;   // price-scale value at the pointer, in the region it is over
    };

    // A chart-local time from a request: "yyyy-MM-dd", or with "THH:mm", ":ss", and ".f" to ".fff".
    struct ChartTime
    {
        int year = 0, month = 0, day = 0;
        int hour = 0, minute = 0, second = 0, millisecond = 0;
        bool dateOnly = false;
    };

    // Empty when the text is not one of the accepted forms or names an impossible date or time.
    std::optional<ChartTime> ParseChartTime(const std::string& text);

    struct BarLookup
    {
        enum class Result
        {
            Found,
            BeforeFirstBar,  // earlier than every loaded bar
            NoBarsThatDay,   // date-only: the trading day has no loaded bars
        };
        Result result = Result::Found;
        int index = 0;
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

        // Fills for the chart's symbol and trade account, 0 = oldest. Fill() returns false when missing.
        virtual int FillCount() = 0;
        virtual bool Fill(int index, FillInfo& fill) = 0;

        // The chart's trade position; false when Sierra Chart has none to report.
        virtual bool Position(PositionInfo& position) = 0;

        virtual CursorInfo Cursor() const = 0;

        // Asks Sierra Chart to save a PNG of this chart after the study function returns, and
        // returns the file path. Throws std::runtime_error when it cannot.
        virtual std::string RequestSnapshot() = 0;

        // The bar containing `time`; a time after the last bar gives the last bar. A date-only time
        // gives the last loaded bar of that trading day (the chart's Session Times decide the day).
        virtual BarLookup FindBar(const ChartTime& time) = 0;

        // The only mutation (docs/safety.md): scroll the chart to bar `index` after the study returns.
        virtual void ScrollToBar(int index) = 0;
    };

    // "<chartId>-<counter>.png" with every character but letters, digits, '-', '_', and '.' replaced by '_'.
    std::string SnapshotFileName(const std::string& chartId, unsigned counter);

    // Answers one chart-routed request. Unknown commands and bad arguments become error replies.
    Json HandleChartCommand(ChartSource& source, const Json& request);

    // A float as JSON with no more digits than the float holds (7065.5, not 7065.5000000001),
    // or null when it is not finite.
    Json FloatJson(float value);
}

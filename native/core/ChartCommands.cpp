#include "core/ChartCommands.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <regex>
#include <set>
#include <stdexcept>

namespace acsilmcp
{
    namespace
    {
        struct Range
        {
            int first = 0;
            int last = -1;
            bool truncated = false;
        };

        int IntArgument(const Json& request, const char* name)
        {
            const auto& value = request.at(name);
            if (!value.is_number_integer())
            {
                throw std::invalid_argument(std::string("\"") + name + "\" must be an integer");
            }
            return value.get<int>();
        }

        // Picks the bar range from "first"/"last", "lastBars", or (neither) the visible range,
        // clamps it to the loaded bars, and keeps the most recent kMaxBarsPerRequest bars of it.
        Range SelectRange(const ChartSource& source, const Json& request)
        {
            const int count = source.BarCount();
            if (count <= 0)
            {
                throw std::invalid_argument("the chart has no bars loaded");
            }

            const bool hasFirst = request.contains("first");
            const bool hasLast = request.contains("last");
            const bool hasLastBars = request.contains("lastBars");
            if (hasFirst != hasLast)
            {
                throw std::invalid_argument("pass both \"first\" and \"last\", or neither");
            }
            if (hasFirst && hasLastBars)
            {
                throw std::invalid_argument("pass \"first\"/\"last\" or \"lastBars\", not both");
            }

            Range range;
            if (hasFirst)
            {
                range.first = IntArgument(request, "first");
                range.last = IntArgument(request, "last");
                if (range.first > range.last)
                {
                    throw std::invalid_argument("\"first\" must not be greater than \"last\"");
                }
            }
            else if (hasLastBars)
            {
                const int lastBars = IntArgument(request, "lastBars");
                if (lastBars < 1)
                {
                    throw std::invalid_argument("\"lastBars\" must be at least 1");
                }
                range.last = count - 1;
                range.first = count - std::min(lastBars, count);
            }
            else
            {
                range.first = source.FirstVisibleBar();
                range.last = source.LastVisibleBar();
            }

            range.first = std::clamp(range.first, 0, count - 1);
            range.last = std::clamp(range.last, 0, count - 1);
            if (range.first > range.last)
            {
                std::swap(range.first, range.last);
            }
            if (range.last - range.first + 1 > kMaxBarsPerRequest)
            {
                range.first = range.last - kMaxBarsPerRequest + 1;
                range.truncated = true;
            }
            return range;
        }

        Json RangeJson(const ChartSource& source, const Range& range)
        {
            Json times = Json::array();
            for (int i = range.first; i <= range.last; ++i)
            {
                times.push_back(source.BarTime(i));
            }
            return Json{
                {"barCount", source.BarCount()},
                {"first", range.first},
                {"last", range.last},
                {"truncated", range.truncated},
                {"time", std::move(times)},
            };
        }

        Json BaseColumn(const ChartSource& source, BaseArray array, const Range& range)
        {
            Json column = Json::array();
            for (int i = range.first; i <= range.last; ++i)
            {
                column.push_back(FloatJson(source.BaseValue(array, i)));
            }
            return column;
        }

        Json StudyJson(const StudyInfo& study)
        {
            Json json{
                {"id", study.id},
                {"name", study.name},
                {"hidden", study.hidden},
                {"dataStartIndex", study.dataStartIndex},
            };
            if (!study.shortName.empty())
            {
                json["shortName"] = study.shortName;
            }
            return json;
        }

        Json GetSummary(ChartSource& source)
        {
            const int count = source.BarCount();
            Json result{
                {"barCount", count},
                {"tickSize", source.TickSize()},
            };

            if (count > 0)
            {
                const int first = std::clamp(source.FirstVisibleBar(), 0, count - 1);
                const int last = std::clamp(source.LastVisibleBar(), first, count - 1);
                result["visible"] = Json{
                    {"first", first},
                    {"last", last},
                    {"firstTime", source.BarTime(first)},
                    {"lastTime", source.BarTime(last)},
                };

                const int index = count - 1;
                result["lastBar"] = Json{
                    {"index", index},
                    {"time", source.BarTime(index)},
                    {"open", FloatJson(source.BaseValue(BaseArray::Open, index))},
                    {"high", FloatJson(source.BaseValue(BaseArray::High, index))},
                    {"low", FloatJson(source.BaseValue(BaseArray::Low, index))},
                    {"close", FloatJson(source.BaseValue(BaseArray::Close, index))},
                    {"volume", FloatJson(source.BaseValue(BaseArray::Volume, index))},
                };
            }

            const CursorInfo cursor = source.Cursor();
            if (cursor.known)
            {
                Json json{
                    {"index", cursor.index},
                    {"yValue", FloatJson(static_cast<float>(cursor.yValue))}, // ActiveToolYValue is a float
                    {"beyondLastBar", cursor.index >= count},
                };
                if (cursor.index >= 0 && cursor.index < count)
                {
                    json["time"] = source.BarTime(cursor.index);
                }
                result["cursor"] = std::move(json);
            }

            Json studies = Json::array();
            for (const auto& study : source.Studies())
            {
                Json json = StudyJson(study);
                Json subgraphs = Json::array();
                for (const auto& subgraph : study.subgraphs)
                {
                    subgraphs.push_back(Json{{"index", subgraph.index}, {"name", subgraph.name}});
                }
                json["subgraphs"] = std::move(subgraphs);
                studies.push_back(std::move(json));
            }
            result["studies"] = std::move(studies);
            return result;
        }

        // Sierra Chart marks "no value" with ±DBL_MAX (for example the price range of a flat position).
        Json DoubleOrNull(double value)
        {
            if (!std::isfinite(value) || std::fabs(value) >= 1e300)
            {
                return nullptr;
            }
            return value;
        }

        Json GetFills(ChartSource& source, const Json& request)
        {
            int maxFills = kDefaultFills;
            if (request.contains("maxFills"))
            {
                maxFills = IntArgument(request, "maxFills");
                if (maxFills < 1 || maxFills > kMaxFills)
                {
                    throw std::invalid_argument("\"maxFills\" must be between 1 and " + std::to_string(kMaxFills));
                }
            }

            const int count = source.FillCount();
            Json fills = Json::array();
            for (int i = std::max(0, count - maxFills); i < count; ++i)
            {
                FillInfo fill;
                if (!source.Fill(i, fill))
                {
                    continue;
                }
                Json json{
                    {"index", i},
                    {"time", fill.time},
                    {"side", fill.side},
                    {"quantity", fill.quantity},
                    {"price", fill.price},
                    {"positionQuantity", fill.positionQuantity},
                    {"simulated", fill.simulated},
                    {"internalOrderId", fill.internalOrderId},
                };
                if (!fill.source.empty())
                {
                    json["source"] = fill.source;
                }
                if (!fill.note.empty())
                {
                    json["note"] = fill.note;
                }
                fills.push_back(std::move(json));
            }

            Json result{{"fillCount", count}, {"fills", std::move(fills)}};

            PositionInfo position;
            if (source.Position(position))
            {
                Json json{
                    {"symbol", position.symbol},
                    {"tradeAccount", position.tradeAccount},
                    {"quantity", position.quantity},
                    {"averagePrice", position.averagePrice},
                    {"openProfitLoss", position.openProfitLoss},
                    {"dailyProfitLoss", position.dailyProfitLoss},
                    {"priceHighDuringPosition", DoubleOrNull(position.priceHighDuringPosition)},
                    {"priceLowDuringPosition", DoubleOrNull(position.priceLowDuringPosition)},
                    {"workingOrdersExist", position.workingOrdersExist},
                };
                if (!position.lastFillTime.empty())
                {
                    json["lastFillTime"] = position.lastFillTime;
                }
                result["position"] = std::move(json);
            }
            else
            {
                result["position"] = nullptr;
            }
            return result;
        }

        Json ScrollTo(ChartSource& source, const Json& request)
        {
            if (!request.contains("time") || !request["time"].is_string())
            {
                throw std::invalid_argument("\"time\" must be a chart-local time string");
            }
            const auto text = request["time"].get<std::string>();
            const auto time = ParseChartTime(text);
            if (!time)
            {
                throw std::invalid_argument("\"" + text + "\" is not a valid time; use yyyy-MM-dd or yyyy-MM-ddTHH:mm[:ss[.fff]]");
            }

            const int count = source.BarCount();
            if (count <= 0)
            {
                throw std::invalid_argument("the chart has no bars loaded");
            }

            const BarLookup lookup = source.FindBar(*time);
            switch (lookup.result)
            {
                case BarLookup::Result::BeforeFirstBar:
                    throw std::invalid_argument(text + " is before the first loaded bar (" + source.BarTime(0) + ")");
                case BarLookup::Result::NoBarsThatDay:
                    throw std::invalid_argument("no bars are loaded for trading day " + text);
                case BarLookup::Result::Found:
                    break;
            }

            const int index = std::clamp(lookup.index, 0, count - 1);
            source.ScrollToBar(index);
            return Json{{"targetIndex", index}, {"targetTime", source.BarTime(index)}};
        }

        Json Snapshot(ChartSource& source)
        {
            try
            {
                return Json{{"path", source.RequestSnapshot()}};
            }
            catch (const std::runtime_error& ex)
            {
                throw std::invalid_argument(std::string("cannot save a chart image: ") + ex.what());
            }
        }

        Json GetBars(const ChartSource& source, const Json& request)
        {
            const Range range = SelectRange(source, request);
            Json result = RangeJson(source, range);
            result["open"] = BaseColumn(source, BaseArray::Open, range);
            result["high"] = BaseColumn(source, BaseArray::High, range);
            result["low"] = BaseColumn(source, BaseArray::Low, range);
            result["close"] = BaseColumn(source, BaseArray::Close, range);
            result["volume"] = BaseColumn(source, BaseArray::Volume, range);
            result["numTrades"] = BaseColumn(source, BaseArray::NumTrades, range);
            result["bidVolume"] = BaseColumn(source, BaseArray::BidVolume, range);
            result["askVolume"] = BaseColumn(source, BaseArray::AskVolume, range);
            return result;
        }

        Json GetStudies(ChartSource& source, const Json& request)
        {
            const Range range = SelectRange(source, request);

            std::set<int> wanted;
            if (request.contains("studies"))
            {
                const auto& ids = request["studies"];
                if (!ids.is_array() || !std::all_of(ids.begin(), ids.end(), [](const Json& id) { return id.is_number_integer(); }))
                {
                    throw std::invalid_argument("\"studies\" must be an array of study ids");
                }
                for (const auto& id : ids)
                {
                    wanted.insert(id.get<int>());
                }
            }

            const auto all = source.Studies();
            for (const int id : wanted)
            {
                if (std::none_of(all.begin(), all.end(), [id](const StudyInfo& study) { return study.id == id; }))
                {
                    throw std::invalid_argument("no study with id " + std::to_string(id) +
                                                " on this chart; GET_SUMMARY lists the studies");
                }
            }

            Json studies = Json::array();
            for (const auto& study : all)
            {
                if (!wanted.empty() && wanted.count(study.id) == 0)
                {
                    continue;
                }

                Json json = StudyJson(study);
                Json subgraphs = Json::array();
                for (const auto& subgraph : study.subgraphs)
                {
                    Json values = Json::array();
                    for (int i = range.first; i <= range.last; ++i)
                    {
                        values.push_back(FloatJson(source.SubgraphValue(study.id, subgraph.index, i)));
                    }
                    subgraphs.push_back(Json{{"index", subgraph.index}, {"name", subgraph.name}, {"values", std::move(values)}});
                }
                json["subgraphs"] = std::move(subgraphs);
                studies.push_back(std::move(json));
            }

            Json result = RangeJson(source, range);
            result["studies"] = std::move(studies);
            return result;
        }
    }

    std::optional<ChartTime> ParseChartTime(const std::string& text)
    {
        static const std::regex pattern(
            R"(^(\d{4})-(\d{2})-(\d{2})(?:[T ](\d{2}):(\d{2})(?::(\d{2})(?:\.(\d{1,3}))?)?)?$)");
        std::smatch match;
        if (!std::regex_match(text, match, pattern))
        {
            return std::nullopt;
        }

        ChartTime time;
        time.year = std::stoi(match[1]);
        time.month = std::stoi(match[2]);
        time.day = std::stoi(match[3]);
        time.dateOnly = !match[4].matched;
        if (!time.dateOnly)
        {
            time.hour = std::stoi(match[4]);
            time.minute = std::stoi(match[5]);
            time.second = match[6].matched ? std::stoi(match[6]) : 0;
            if (match[7].matched)
            {
                std::string fraction = match[7];
                fraction.resize(3, '0'); // ".5" is 500 ms
                time.millisecond = std::stoi(fraction);
            }
        }

        static constexpr int kDaysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (time.year < 1900 || time.month < 1 || time.month > 12)
        {
            return std::nullopt;
        }
        const bool leap = (time.year % 4 == 0 && time.year % 100 != 0) || time.year % 400 == 0;
        const int days = kDaysInMonth[time.month - 1] + (time.month == 2 && leap ? 1 : 0);
        if (time.day < 1 || time.day > days || time.hour > 23 || time.minute > 59 || time.second > 59)
        {
            return std::nullopt;
        }
        return time;
    }

    std::string SnapshotFileName(const std::string& chartId, unsigned counter)
    {
        std::string name = chartId + "-" + std::to_string(counter);
        for (char& c : name)
        {
            const bool keep = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                              c == '-' || c == '_' || c == '.';
            if (!keep)
            {
                c = '_';
            }
        }
        return name + ".png";
    }

    Json FloatJson(float value)
    {
        if (!std::isfinite(value))
        {
            return nullptr;
        }

        // Shortest text that round-trips the float, read back as a double.
        char text[32];
        const auto end = std::to_chars(text, text + sizeof(text) - 1, value).ptr;
        *end = '\0';
        return std::strtod(text, nullptr);
    }

    Json HandleChartCommand(ChartSource& source, const Json& request)
    {
        const auto cmd = request.value("cmd", std::string());
        try
        {
            if (cmd == "GET_SUMMARY")
            {
                return OkReply(GetSummary(source));
            }
            if (cmd == "GET_BARS")
            {
                return OkReply(GetBars(source, request));
            }
            if (cmd == "GET_STUDIES")
            {
                return OkReply(GetStudies(source, request));
            }
            if (cmd == "GET_FILLS")
            {
                return OkReply(GetFills(source, request));
            }
            if (cmd == "SNAPSHOT")
            {
                return OkReply(Snapshot(source));
            }
            if (cmd == "SCROLL_TO")
            {
                return OkReply(ScrollTo(source, request));
            }
        }
        catch (const std::invalid_argument& ex)
        {
            return ErrorReply(cmd + ": " + ex.what());
        }
        return ErrorReply("unknown chart command " + cmd);
    }
}

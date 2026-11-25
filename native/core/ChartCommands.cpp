#include "core/ChartCommands.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <set>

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
        }
        catch (const std::invalid_argument& ex)
        {
            return ErrorReply(cmd + ": " + ex.what());
        }
        return ErrorReply("unknown chart command " + cmd);
    }
}

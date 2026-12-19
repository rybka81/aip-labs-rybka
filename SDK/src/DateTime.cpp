#include "DateTime.h"
#include "IsoFields.h"

#include <stdexcept>

namespace sdk::date_time
{
namespace
{
using boost::gregorian::date;
using boost::posix_time::ptime;
using boost::posix_time::milliseconds;

const ptime Epoch(date(1970, 1, 1));
constexpr std::uint64_t MillisecondsPerDay = 86400000;

date MakeDate(const iso::DateFields& fields)
{
    try
    {
        return date(fields.year, fields.month, fields.day);
    }
    catch (const std::out_of_range&)
    {
        throw std::invalid_argument("Invalid calendar date");
    }
}
}

std::uint64_t ToMilliseconds(const ptime& time)
{
    if (time.is_special() || time < Epoch)
    {
        throw std::invalid_argument("Expected a time at or after the Unix epoch");
    }
    return (time - Epoch).total_milliseconds();
}

ptime FromMilliseconds(std::uint64_t value)
{
    if (value > iso::MaxMilliseconds)
    {
        throw std::out_of_range("Milliseconds exceed the year 9999");
    }
    const auto days = static_cast<long>(value / MillisecondsPerDay);
    return ptime(Epoch.date() + boost::gregorian::days(days),
                 milliseconds(value % MillisecondsPerDay));
}

std::string ToIsoString(std::uint64_t value)
{
    auto text = boost::posix_time::to_iso_extended_string(FromMilliseconds(value));
    if (text.size() == 19)
    {
        text += ".000";
    }
    text.resize(23);
    return text + 'Z';
}

std::uint64_t FromIsoString(const std::string& text)
{
    using namespace boost::posix_time;
    const auto fields = iso::ParseDateTime(text);
    const auto timeOfDay = hours(fields.hour) + minutes(fields.minute) +
                           seconds(fields.second) + milliseconds(fields.millisecond);
    return ToMilliseconds(ptime(MakeDate(fields.date), timeOfDay));
}

date ParseDate(const std::string& text)
{
    return MakeDate(iso::ParseDate(text));
}

unsigned CountWorkdays(const date& first, const date& last)
{
    if (first.is_special() || last.is_special() || last < first)
    {
        throw std::invalid_argument("Expected dates in chronological order");
    }

    const auto days = (last - first).days();
    unsigned workdays = static_cast<unsigned>(days / 7 * 5);
    const date remainderStart = last - boost::gregorian::days(days % 7);
    for (boost::gregorian::day_iterator day(remainderStart); *day < last; ++day)
    {
        const auto weekday = day->day_of_week();
        if (weekday != boost::date_time::Saturday && weekday != boost::date_time::Sunday)
        {
            ++workdays;
        }
    }
    return workdays;
}
}

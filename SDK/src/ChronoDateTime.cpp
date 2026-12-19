#include "ChronoDateTime.h"
#include "IsoFields.h"

#include <chrono>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>

namespace sdk::chrono_date_time
{
namespace
{
using namespace std::chrono;
using Days = duration<std::int64_t, std::ratio<86400>>;

// C++17 has durations, but its standard library has no Gregorian calendar API.
bool IsLeapYear(int year)
{
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

int DaysInMonth(int year, int month)
{
    constexpr int lengths[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return lengths[month - 1] + (month == 2 && IsLeapYear(year));
}

int DaysBeforeYear(int year)
{
    const int previous = year - 1;
    return previous * 365 + previous / 4 - previous / 100 + previous / 400;
}

milliseconds ToDuration(const iso::DateTimeFields& fields)
{
    const auto [year, month, day] = fields.date;
    if (year < 1970)
    {
        throw std::invalid_argument("Expected a time at or after the Unix epoch");
    }
    if (month < 1 || month > 12 || day < 1 || day > DaysInMonth(year, month))
    {
        throw std::invalid_argument("Invalid calendar date");
    }
    int days = DaysBeforeYear(year) - DaysBeforeYear(1970) + day - 1;
    for (int earlierMonth = 1; earlierMonth < month; ++earlierMonth)
    {
        days += DaysInMonth(year, earlierMonth);
    }
    return Days(days) + hours(fields.hour) + minutes(fields.minute) +
           seconds(fields.second) + milliseconds(fields.millisecond);
}

iso::DateTimeFields FromDuration(std::uint64_t value)
{
    if (value > iso::MaxMilliseconds)
    {
        throw std::out_of_range("Milliseconds exceed the year 9999");
    }
    const milliseconds elapsed(value);
    const auto days = duration_cast<Days>(elapsed);
    const auto timeOfDay = elapsed - days;

    // Ignoring leap days estimates a year at or after the actual year.
    const auto calendarDay = days.count() + DaysBeforeYear(1970);
    int year = 1970 + static_cast<int>(days.count() / 365);
    while (DaysBeforeYear(year) > calendarDay)
    {
        --year;
    }
    int day = static_cast<int>(calendarDay - DaysBeforeYear(year)) + 1;
    int month = 1;
    while (day > DaysInMonth(year, month))
    {
        day -= DaysInMonth(year, month);
        ++month;
    }
    return {{year, month, day},
            static_cast<int>(duration_cast<hours>(timeOfDay).count()),
            static_cast<int>(duration_cast<minutes>(timeOfDay).count() % 60),
            static_cast<int>(duration_cast<seconds>(timeOfDay).count() % 60),
            static_cast<int>(timeOfDay.count() % 1000)};
}
}

std::uint64_t ToMilliseconds(const boost::posix_time::ptime& time)
{
    if (time.is_special())
    {
        throw std::invalid_argument("Expected a time at or after the Unix epoch");
    }
    const auto date = time.date();
    const auto clock = time.time_of_day();
    const int ms = static_cast<int>(clock.fractional_seconds() * 1000 / clock.ticks_per_second());
    // The ptime signature is shared with the Boost implementation. Use it only to read fields.
    return ToDuration({{date.year(), date.month(), date.day()},
                       static_cast<int>(clock.hours()), static_cast<int>(clock.minutes()),
                       static_cast<int>(clock.seconds()), ms}).count();
}

boost::posix_time::ptime FromMilliseconds(std::uint64_t milliseconds)
{
    const auto fields = FromDuration(milliseconds);
    const auto date = boost::gregorian::date(fields.date.year, fields.date.month, fields.date.day);
    namespace posix = boost::posix_time;
    const auto clock = posix::hours(fields.hour) + posix::minutes(fields.minute) +
                       posix::seconds(fields.second) + posix::milliseconds(fields.millisecond);
    return posix::ptime(date, clock);
}

std::string ToIsoString(std::uint64_t milliseconds)
{
    const auto fields = FromDuration(milliseconds);
    std::ostringstream text;
    text.imbue(std::locale::classic());
    text << std::setfill('0') << std::setw(4) << fields.date.year
         << '-' << std::setw(2) << fields.date.month << '-' << std::setw(2) << fields.date.day
         << 'T' << std::setw(2) << fields.hour << ':' << std::setw(2) << fields.minute
         << ':' << std::setw(2) << fields.second << '.' << std::setw(3) << fields.millisecond << 'Z';
    return text.str();
}

std::uint64_t FromIsoString(const std::string& text)
{
    return ToDuration(iso::ParseDateTime(text)).count();
}
}

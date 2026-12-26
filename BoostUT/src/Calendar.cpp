#include "Calendar.h"

#include <array>
#include <stdexcept>

namespace NCalendar {
namespace {

using boost::gregorian::date;
using boost::gregorian::days;

bool IsWorkday(date day, const std::set<date>& holidays) {
    const auto weekday = day.day_of_week();
    return weekday != boost::date_time::Saturday && weekday != boost::date_time::Sunday &&
           holidays.count(day) == 0;
}

void RequireFinite(date day) {
    if (day.is_special()) {
        throw std::invalid_argument("Expected a finite date");
    }
}

}

bool IsLeapYear(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

int DaysInMonth(int year, int month) {
    constexpr std::array<int, 12> monthLengths = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        throw std::out_of_range("Month must be in [1, 12]");
    }
    return monthLengths[month - 1] + (month == 2 && IsLeapYear(year));
}

int CountWorkdays(date from, date to) {
    return CountWorkdays(from, to, {});
}

int CountWorkdays(date from, date to, const std::set<date>& holidays) {
    RequireFinite(from);
    RequireFinite(to);
    if (from > to) {
        throw std::invalid_argument("Start date is after end date");
    }
    int count = 0;
    for (date day = from; day < to; day += days(1)) {
        count += IsWorkday(day, holidays);
    }
    return count + IsWorkday(to, holidays);
}

date AddWorkdays(date from, int count) {
    return AddWorkdays(from, count, {});
}

date AddWorkdays(date from, int count, const std::set<date>& holidays) {
    RequireFinite(from);
    const int step = count < 0 ? -1 : 1;
    const date boundary = step > 0 ? date(9999, 12, 31) : date(1400, 1, 1);
    while (count != 0) {
        if (from == boundary) {
            throw std::out_of_range("Result is outside the supported date range");
        }
        from += days(step);
        if (IsWorkday(from, holidays)) {
            count -= step;
        }
    }
    return from;
}

}

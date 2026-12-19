#pragma once

#include <cstdint>
#include <string_view>

namespace sdk::iso
{
// 9999-12-31T23:59:59.999Z, the last millisecond supported by Boost dates.
constexpr std::uint64_t MaxMilliseconds = 253402300799999ULL;

struct DateFields
{
    int year;
    int month;
    int day;
};

struct DateTimeFields
{
    DateFields date;
    int hour;
    int minute;
    int second;
    int millisecond;
};

DateFields ParseDate(std::string_view text);
DateTimeFields ParseDateTime(std::string_view text);
}

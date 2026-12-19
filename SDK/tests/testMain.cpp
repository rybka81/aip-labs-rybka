#define BOOST_TEST_MODULE SDKTests
#include <boost/test/unit_test.hpp>

#include "ChronoDateTime.h"
#include "DateTime.h"

#include <limits>
#include <stdexcept>

namespace dates = sdk::date_time;
namespace chronoDates = sdk::chrono_date_time;
using boost::gregorian::date;
using boost::posix_time::ptime;

BOOST_AUTO_TEST_CASE(UnixEpoch)
{
    const ptime epoch(date(1970, 1, 1));
    BOOST_CHECK_EQUAL(dates::ToMilliseconds(epoch), 0u);
    BOOST_CHECK_EQUAL(dates::FromMilliseconds(0), epoch);
    BOOST_CHECK_EQUAL(dates::ToIsoString(0), "1970-01-01T00:00:00.000Z");
    BOOST_CHECK_EQUAL(dates::FromIsoString("1970-01-01T00:00:00.000Z"), 0u);
}

BOOST_AUTO_TEST_CASE(MillisecondsAreZeroPadded)
{
    BOOST_CHECK_EQUAL(dates::ToIsoString(1), "1970-01-01T00:00:00.001Z");
    BOOST_CHECK_EQUAL(dates::ToIsoString(1010), "1970-01-01T00:00:01.010Z");
}

BOOST_AUTO_TEST_CASE(LeapDay)
{
    const ptime leapDay(date(2024, 2, 29));
    BOOST_CHECK_EQUAL(dates::ToMilliseconds(leapDay), 1709164800000ULL);
    BOOST_CHECK_EQUAL(dates::FromMilliseconds(1709164800000ULL), leapDay);
    BOOST_CHECK_EQUAL(dates::ToIsoString(1709164800000ULL), "2024-02-29T00:00:00.000Z");
}

BOOST_AUTO_TEST_CASE(CenturyLeapYear)
{
    BOOST_CHECK_EQUAL(dates::FromIsoString("2000-02-29T00:00:00.000Z"), 951782400000ULL);
    BOOST_CHECK_EQUAL(chronoDates::FromIsoString("2000-02-29T00:00:00.000Z"), 951782400000ULL);
}

BOOST_AUTO_TEST_CASE(YearBoundary)
{
    const auto newYear = dates::FromIsoString("2026-01-01T00:00:00.000Z");
    BOOST_CHECK_EQUAL(newYear, 1767225600000ULL);
    BOOST_CHECK_EQUAL(dates::ToIsoString(newYear - 1), "2025-12-31T23:59:59.999Z");
    BOOST_CHECK_EQUAL(chronoDates::ToIsoString(newYear - 1), "2025-12-31T23:59:59.999Z");
}

BOOST_AUTO_TEST_CASE(IsoRoundTrip)
{
    for (const auto value : {0ULL, 1ULL, 123ULL, 86399999ULL, 86400000ULL, 1793914607123ULL})
    {
        BOOST_TEST_CONTEXT("milliseconds = " << value)
        {
            BOOST_CHECK_EQUAL(dates::FromIsoString(dates::ToIsoString(value)), value);
            BOOST_CHECK_EQUAL(chronoDates::FromIsoString(chronoDates::ToIsoString(value)), value);
        }
    }
}

BOOST_AUTO_TEST_CASE(InvalidIsoSyntax)
{
    for (const auto* text : {"", "2024-02-29", "2024-2-29T00:00:00.000Z",
                             "2024-02-29 00:00:00.000Z", "2024-02-29T00:00:00Z",
                             "2024-02-29T00:00:00.000+00:00", "2024-02-29T00:00:00.000Zx",
                             "2024-02-29T00:00:00.0x0Z"})
    {
        BOOST_TEST_CONTEXT(text)
        {
            BOOST_CHECK_THROW(dates::FromIsoString(text), std::invalid_argument);
            BOOST_CHECK_THROW(chronoDates::FromIsoString(text), std::invalid_argument);
        }
    }
}

BOOST_AUTO_TEST_CASE(InvalidCalendarDate)
{
    for (const auto* text : {"2023-02-29T00:00:00.000Z", "2100-02-29T00:00:00.000Z",
                             "2024-13-01T00:00:00.000Z", "2024-04-31T00:00:00.000Z",
                             "2024-01-00T00:00:00.000Z"})
    {
        BOOST_CHECK_THROW(dates::FromIsoString(text), std::invalid_argument);
        BOOST_CHECK_THROW(chronoDates::FromIsoString(text), std::invalid_argument);
    }
}

BOOST_AUTO_TEST_CASE(InvalidTimeOfDay)
{
    for (const auto* text : {"2024-02-29T24:00:00.000Z", "2024-02-29T00:60:00.000Z",
                             "2024-02-29T00:00:60.000Z"})
    {
        BOOST_CHECK_THROW(dates::FromIsoString(text), std::invalid_argument);
        BOOST_CHECK_THROW(chronoDates::FromIsoString(text), std::invalid_argument);
    }
}

BOOST_AUTO_TEST_CASE(BeforeEpoch)
{
    const ptime old(date(1969, 12, 31));
    BOOST_CHECK_THROW(dates::ToMilliseconds(old), std::invalid_argument);
    BOOST_CHECK_THROW(chronoDates::ToMilliseconds(old), std::invalid_argument);
    BOOST_CHECK_THROW(dates::FromIsoString("1969-12-31T23:59:59.999Z"), std::invalid_argument);
    BOOST_CHECK_THROW(chronoDates::FromIsoString("1969-12-31T23:59:59.999Z"), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(SpecialPtime)
{
    BOOST_CHECK_THROW(dates::ToMilliseconds(ptime()), std::invalid_argument);
    BOOST_CHECK_THROW(chronoDates::ToMilliseconds(ptime()), std::invalid_argument);
}

BOOST_AUTO_TEST_CASE(MaximumSupportedDate)
{
    constexpr auto last = 253402300799999ULL;
    constexpr auto iso = "9999-12-31T23:59:59.999Z";
    BOOST_CHECK_EQUAL(dates::ToIsoString(last), iso);
    BOOST_CHECK_EQUAL(chronoDates::ToIsoString(last), iso);
    BOOST_CHECK_EQUAL(dates::FromIsoString(iso), last);
    BOOST_CHECK_EQUAL(chronoDates::FromIsoString(iso), last);
    BOOST_CHECK_EQUAL(dates::FromMilliseconds(last), chronoDates::FromMilliseconds(last));
}

BOOST_AUTO_TEST_CASE(ExcessiveMillisecondCount)
{
    for (const auto value : {253402300800000ULL, std::numeric_limits<unsigned long long>::max()})
    {
        BOOST_CHECK_THROW(dates::FromMilliseconds(value), std::out_of_range);
        BOOST_CHECK_THROW(chronoDates::FromMilliseconds(value), std::out_of_range);
    }
}

BOOST_AUTO_TEST_CASE(BoostAndChronoAgree)
{
    for (const auto* text : {"1970-01-01T00:00:00.000Z", "1999-12-31T23:59:59.999Z",
                             "2024-02-29T12:34:56.789Z", "2100-03-01T00:00:00.001Z",
                             "2400-02-29T23:59:59.999Z", "9000-01-01T00:00:00.090Z"})
    {
        BOOST_TEST_CONTEXT(text)
        {
            const auto value = dates::FromIsoString(text);
            BOOST_CHECK_EQUAL(chronoDates::FromIsoString(text), value);
            const auto time = dates::FromMilliseconds(value);
            BOOST_CHECK_EQUAL(chronoDates::FromMilliseconds(value), time);
            BOOST_CHECK_EQUAL(chronoDates::ToMilliseconds(time), value);
            BOOST_CHECK_EQUAL(dates::ToMilliseconds(time), value);
            BOOST_CHECK_EQUAL(chronoDates::ToIsoString(value), dates::ToIsoString(value));
        }
    }
}

BOOST_AUTO_TEST_CASE(SubmillisecondTimeIsTruncated)
{
    const ptime time(date(1970, 1, 1), boost::posix_time::microseconds(1999));
    BOOST_CHECK_EQUAL(dates::ToMilliseconds(time), 1u);
    BOOST_CHECK_EQUAL(chronoDates::ToMilliseconds(time), 1u);
}

BOOST_AUTO_TEST_CASE(WorkdaysAcrossWeeks)
{
    BOOST_CHECK_EQUAL(dates::CountWorkdays(date(2026, 11, 6), date(2026, 11, 16)), 6u);
    BOOST_CHECK_EQUAL(dates::CountWorkdays(date(2026, 11, 9), date(2026, 11, 10)), 1u);
}

BOOST_AUTO_TEST_CASE(WeekendAndEmptyInterval)
{
    BOOST_CHECK_EQUAL(dates::CountWorkdays(date(2026, 11, 7), date(2026, 11, 9)), 0u);
    BOOST_CHECK_EQUAL(dates::CountWorkdays(date(2026, 11, 9), date(2026, 11, 9)), 0u);
}

BOOST_AUTO_TEST_CASE(WorkdaysAcrossYear)
{
    BOOST_CHECK_EQUAL(dates::CountWorkdays(date(2025, 12, 31), date(2026, 1, 3)), 3u);
}

BOOST_AUTO_TEST_CASE(InvalidWorkdayArguments)
{
    BOOST_CHECK_THROW(dates::CountWorkdays(date(2026, 11, 9), date(2026, 11, 7)), std::invalid_argument);
    BOOST_CHECK_THROW(dates::CountWorkdays(date(), date(2026, 11, 9)), std::invalid_argument);
    BOOST_CHECK_THROW(dates::ParseDate("2025-02-29"), std::invalid_argument);
    BOOST_CHECK_THROW(dates::ParseDate("2024-2-29"), std::invalid_argument);
    BOOST_CHECK_EQUAL(dates::ParseDate("2024-02-29"), date(2024, 2, 29));
}

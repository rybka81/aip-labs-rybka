#include "Calendar.h"

#include <boost/test/data/monomorphic.hpp>
#include <boost/test/data/test_case.hpp>
#include <boost/test/unit_test.hpp>

#include <array>
#include <random>
#include <stdexcept>

namespace bdata = boost::unit_test::data;
namespace utf = boost::unit_test;
using boost::gregorian::date;
using boost::gregorian::days;
using namespace NCalendar;

namespace {

struct Holidays {
    const std::set<date> holidays{date(2024, 1, 1), date(2024, 5, 1), date(2024, 5, 4)};
};

const int years[] = {1900, 2000, 2023, 2024, 2100};
const bool leap[] = {false, true, false, true, false};
const int monthYears[] = {2023, 2024};
const std::array<int, 12> commonMonths{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
const std::array<int, 12> leapMonths{31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

}

BOOST_AUTO_TEST_SUITE(CalendarSuite, *utf::label("calendar"))

BOOST_AUTO_TEST_SUITE(MonthsSuite)

BOOST_DATA_TEST_CASE(LeapYears, bdata::make(years) ^ bdata::make(leap), year, expected) {
    BOOST_TEST(IsLeapYear(year) == expected);
}

BOOST_DATA_TEST_CASE(MonthLengths, bdata::make(monthYears) * bdata::xrange(1, 13), year, month) {
    const auto& expected = year == 2024 ? leapMonths : commonMonths;
    BOOST_TEST(DaysInMonth(year, month) == expected.at(month - 1));
}

BOOST_AUTO_TEST_CASE(InvalidMonth) {
    BOOST_CHECK_THROW(DaysInMonth(2024, 0), std::out_of_range);
    BOOST_CHECK_THROW(DaysInMonth(2024, 13), std::out_of_range);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_CASE(ClosedInterval, *utf::description("Both endpoints are included")) {
    const date friday(2024, 5, 3);
    BOOST_TEST(CountWorkdays(friday, friday) == 1);
    BOOST_TEST(CountWorkdays(friday, date(2024, 5, 6)) == 2);
    BOOST_TEST(CountWorkdays(date(2024, 5, 4), date(2024, 5, 5)) == 0);
    BOOST_CHECK_THROW(CountWorkdays(date(2024, 5, 6), friday), std::invalid_argument);
}

BOOST_FIXTURE_TEST_CASE(HolidayAndMonthBoundary, Holidays) {
    const date start(2024, 4, 30);
    BOOST_TEST(CountWorkdays(start, date(2024, 5, 6), holidays) == 4);
    BOOST_TEST(CountWorkdays(date(2024, 5, 1), date(2024, 5, 1), holidays) == 0);
    BOOST_TEST(AddWorkdays(start, 1, holidays) == date(2024, 5, 2));
    BOOST_TEST(AddWorkdays(date(2024, 5, 2), -1, holidays) == start);
}

BOOST_FIXTURE_TEST_CASE(YearBoundaryAndZero, Holidays) {
    BOOST_TEST(AddWorkdays(date(2023, 12, 29), 1, holidays) == date(2024, 1, 2));
    BOOST_TEST(AddWorkdays(date(2024, 1, 2), -1, holidays) == date(2023, 12, 29));
    BOOST_TEST(CountWorkdays(date(2023, 12, 29), date(2024, 1, 2), holidays) == 2);
    BOOST_TEST(AddWorkdays(date(2024, 1, 1), 0, holidays) == date(2024, 1, 1));
    BOOST_TEST(AddWorkdays(date(2024, 5, 4), 0) == date(2024, 5, 4));
}

BOOST_AUTO_TEST_CASE(DateRange) {
    const date last(9999, 12, 31);
    BOOST_TEST(CountWorkdays(last, last) == 1);
    BOOST_CHECK_THROW(AddWorkdays(last, 1), std::out_of_range);
    BOOST_CHECK_THROW(AddWorkdays(date(1400, 1, 1), -1), std::out_of_range);
    BOOST_CHECK_THROW(CountWorkdays(date(), last), std::invalid_argument);
}

BOOST_DATA_TEST_CASE(WorkdayConsistency,
    bdata::xrange(100) ^
    bdata::random((bdata::seed = 2024, bdata::distribution = std::uniform_int_distribution<int>(0, 365))) ^
    bdata::random((bdata::seed = 42, bdata::distribution = std::uniform_int_distribution<int>(0, 50))),
    index, offset, count) {
    BOOST_TEST_CONTEXT("sample " << index) {
        const Holidays fixture;
        const date start = date(2024, 1, 1) + days(offset);
        const date end = AddWorkdays(start, count, fixture.holidays);
        BOOST_REQUIRE(end >= start);

        const auto day = start.day_of_week().as_number();
        const bool startIsWorkday = day >= 1 && day <= 5 && fixture.holidays.count(start) == 0;
        BOOST_TEST(CountWorkdays(start, end, fixture.holidays) == count + int(startIsWorkday));
    }
}

BOOST_AUTO_TEST_SUITE_END()

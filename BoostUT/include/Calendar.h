#pragma once

#include <boost/date_time/gregorian/gregorian.hpp>

#include <set>

namespace NCalendar {

bool IsLeapYear(int year);
int DaysInMonth(int year, int month);

// Count workdays in the closed interval [from, to].
int CountWorkdays(boost::gregorian::date from, boost::gregorian::date to);
int CountWorkdays(boost::gregorian::date from, boost::gregorian::date to,
                  const std::set<boost::gregorian::date>& holidays);

// Start counting after from (before from for negative days).
// Zero returns from, even if it is not a workday.
boost::gregorian::date AddWorkdays(boost::gregorian::date from, int days);
boost::gregorian::date AddWorkdays(boost::gregorian::date from, int days,
                                  const std::set<boost::gregorian::date>& holidays);

}

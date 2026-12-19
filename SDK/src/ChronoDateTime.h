#pragma once

#include <cstdint>
#include <string>

#include <boost/date_time/posix_time/posix_time.hpp>

namespace sdk::chrono_date_time
{
std::uint64_t ToMilliseconds(const boost::posix_time::ptime& time);
boost::posix_time::ptime FromMilliseconds(std::uint64_t milliseconds);
std::string ToIsoString(std::uint64_t milliseconds);
std::uint64_t FromIsoString(const std::string& text);
}

#include <cstdint>
#include <iostream>

#include <boost/date_time/posix_time/posix_time.hpp>

int main()
{
    const boost::posix_time::ptime epoch(boost::gregorian::date(1970, 1, 1));
    const auto now = boost::posix_time::second_clock::universal_time();
    std::cout << "ptime=" << now
              << " milliseconds=" << (now - epoch).total_milliseconds() << '\n';
}

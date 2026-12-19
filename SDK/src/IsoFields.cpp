#include "IsoFields.h"

#include <stdexcept>

namespace sdk::iso
{
namespace
{
int ReadDigits(std::string_view text)
{
    int value = 0;
    for (const char digit : text)
    {
        if (digit < '0' || digit > '9')
        {
            throw std::invalid_argument("Date and time fields must contain digits");
        }
        value = value * 10 + digit - '0';
    }
    return value;
}
}

DateFields ParseDate(std::string_view text)
{
    if (text.size() != 10 || text[4] != '-' || text[7] != '-')
    {
        throw std::invalid_argument("Expected a date in YYYY-MM-DD format");
    }
    return {ReadDigits(text.substr(0, 4)), ReadDigits(text.substr(5, 2)),
            ReadDigits(text.substr(8, 2))};
}

DateTimeFields ParseDateTime(std::string_view text)
{
    if (text.size() != 24 || text[10] != 'T' || text[13] != ':' || text[16] != ':' ||
        text[19] != '.' || text[23] != 'Z')
    {
        throw std::invalid_argument("Expected UTC time in YYYY-MM-DDTHH:MM:SS.mmmZ format");
    }
    const DateTimeFields fields{ParseDate(text.substr(0, 10)), ReadDigits(text.substr(11, 2)),
                                ReadDigits(text.substr(14, 2)), ReadDigits(text.substr(17, 2)),
                                ReadDigits(text.substr(20, 3))};
    if (fields.hour >= 24 || fields.minute >= 60 || fields.second >= 60)
    {
        throw std::invalid_argument("Time of day is out of range");
    }
    return fields;
}
}

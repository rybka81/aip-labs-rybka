#include "DateTime.h"

#include <charconv>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

#include <boost/program_options.hpp>

namespace
{
std::uint64_t ParseMilliseconds(const std::string& text)
{
    std::uint64_t value = 0;
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end)
    {
        throw std::invalid_argument("Expected an unsigned 64-bit integer for <ms>");
    }
    return value;
}

void PrintHelp(std::ostream& output, const boost::program_options::options_description& options)
{
    output << "Usage:\n"
           << "  SDK --help\n"
           << "  SDK --to-iso <ms>\n"
           << "  SDK --from-iso <string>\n"
           << "  SDK --workdays <date1> <date2>\n"
           << options << '\n';
}
}

int main(int argc, char* argv[])
{
    namespace po = boost::program_options;
    namespace dates = sdk::date_time;

    po::options_description options("Options");
    options.add_options()
        ("help", "Show usage")
        ("to-iso", po::value<std::string>()->value_name("ms"), "Format Unix milliseconds as UTC")
        ("from-iso", po::value<std::string>()->value_name("string"), "Parse YYYY-MM-DDTHH:MM:SS.mmmZ")
        ("workdays", po::value<std::vector<std::string>>()->multitoken()->value_name("date1 date2"),
         "Count weekdays in [date1, date2), dates in YYYY-MM-DD");

    try
    {
        const auto parsed = po::command_line_parser(argc, argv).options(options)
            .style(po::command_line_style::default_style & ~po::command_line_style::allow_guessing)
            .run();
        if (parsed.options.size() != 1 || parsed.options.front().position_key >= 0)
        {
            throw std::invalid_argument("Specify exactly one option with its arguments");
        }

        po::variables_map args;
        po::store(parsed, args);
        po::notify(args);
        if (args.count("help"))
        {
            PrintHelp(std::cout, options);
        }
        else if (args.count("to-iso"))
        {
            std::cout << dates::ToIsoString(ParseMilliseconds(args["to-iso"].as<std::string>())) << '\n';
        }
        else if (args.count("from-iso"))
        {
            std::cout << dates::FromIsoString(args["from-iso"].as<std::string>()) << '\n';
        }
        else
        {
            const auto& arguments = args["workdays"].as<std::vector<std::string>>();
            if (arguments.size() != 2)
            {
                throw std::invalid_argument("--workdays requires exactly two dates");
            }
            const auto first = dates::ParseDate(arguments[0]);
            const auto last = dates::ParseDate(arguments[1]);
            std::cout << dates::CountWorkdays(first, last) << '\n';
        }
        return EXIT_SUCCESS;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Error: " << error.what() << "\n\n";
        PrintHelp(std::cerr, options);
        return EXIT_FAILURE;
    }
}

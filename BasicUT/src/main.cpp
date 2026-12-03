#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include "Converter.h"
#include "MassConverter.h"

int main(int argc, char* argv[])
{
    double input = 0.0;
    int ct = 0;
    std::string mode = "length";

    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--in" && i + 1 < argc)
        {
            input = std::stod(argv[++i]);
        }
        else if (arg == "--ct" && i + 1 < argc)
        {
            ct = std::stoi(argv[++i]);
        }
        else if (arg == "--mode" && i + 1 < argc)
        {
            mode = argv[++i];
        }
        else if (arg == "--help")
        {
            std::cout << "Usage: --in <input> --ct <conversion_type> [--mode length|mass]\n";
            return 0;
        }
    }

    try
    {
        if (mode == "length")
        {
            NConverter::EConversionType type = static_cast<NConverter::EConversionType>(ct);
            double result = NConverter::Convert(input, type);
            std::cout << input << " " << ct << " equals " << result << std::endl;
        }
        else if (mode == "mass")
        {
            NMassConverter::EMassConversionType type = static_cast<NMassConverter::EMassConversionType>(ct);
            double result = NMassConverter::Convert(input, type);
            std::cout << input << " " << ct << " equals " << result << std::endl;
        }
        else
        {
            std::cerr << "Unknown mode: " << mode << std::endl;
            return 1;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
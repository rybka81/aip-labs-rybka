#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <cmath>
#include <stdexcept>
#include "Converter.h"
#include "MassConverter.h"

class CFixture
{
public:
    void AddTest(const std::string& name, std::function<int()> test)
    {
        tests.push_back({name, test});
    }

    void Run()
    {
        std::cout << "Running " << tests.size() << " tests...\n";
        int passed = 0;
        int failed = 0;

        for (size_t i = 0; i < tests.size(); ++i)
        {
            int result = 0;
            try
            {
                result = tests[i].second();
            }
            catch (...)
            {
                result = 1; // Исключение — провал
            }

            if (result == 0)
            {
                std::cout << "[PASS] " << tests[i].first << "\n";
                passed++;
            }
            else
            {
                std::cout << "[FAIL] " << tests[i].first << "\n";
                failed++;
            }
        }

        std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
        if (failed > 0)
            exit(1); // Возвращаем код 1 при провале
    }

private:
    std::vector<std::pair<std::string, std::function<int()>>> tests;
};

bool IsEqual(double a, double b, double eps = 1e-9)
{
    return std::fabs(a - b) < eps;
}

int TestMillimeterToMeter() { return IsEqual(NConverter::Convert(1500., NConverter::EConversionType::MillimeterToMeter), 1.5) ? 0 : 1; }
int TestCentimeterToMeter() { return IsEqual(NConverter::Convert(150., NConverter::EConversionType::CentimeterToMeter), 1.5) ? 0 : 1; }
int TestDecimeterToMeter() { return IsEqual(NConverter::Convert(15., NConverter::EConversionType::DecimeterToMeter), 1.5) ? 0 : 1; }
int TestMeterToKilometer() { return IsEqual(NConverter::Convert(1500., NConverter::EConversionType::MeterToKilometer), 1.5) ? 0 : 1; }

int TestNegativeInput()
{
    try { NConverter::Convert(-1.0, NConverter::EConversionType::MillimeterToMeter); }
    catch (const std::invalid_argument&) { return 0; }
    return 1;
}

int TestUnsupportedConversionType()
{
    try { NConverter::Convert(1.0, NConverter::EConversionType::UnsupportedConversion); }
    catch (const std::invalid_argument&) { return 0; }
    return 1;
}

int TestZeroInput() { return IsEqual(NConverter::Convert(0., NConverter::EConversionType::MillimeterToMeter), 0.) ? 0 : 1; }

// --- Тесты для массы ---
int TestMilligramToGram() { return IsEqual(NMassConverter::Convert(1500., NMassConverter::EMassConversionType::MilligramToGram), 1.5) ? 0 : 1; }
int TestGramToKilogram() { return IsEqual(NMassConverter::Convert(1500., NMassConverter::EMassConversionType::GramToKilogram), 1.5) ? 0 : 1; }
int TestKilogramToTon() { return IsEqual(NMassConverter::Convert(1500., NMassConverter::EMassConversionType::KilogramToTon), 1.5) ? 0 : 1; }
int TestTonToKilogram() { return IsEqual(NMassConverter::Convert(1.5, NMassConverter::EMassConversionType::TonToKilogram), 1500.) ? 0 : 1; }
int TestPoundToKilogram() { return IsEqual(NMassConverter::Convert(1., NMassConverter::EMassConversionType::PoundToKilogram), 0.45359237) ? 0 : 1; }

int TestMassNegativeInput()
{
    try { NMassConverter::Convert(-1.0, NMassConverter::EMassConversionType::GramToKilogram); }
    catch (const std::invalid_argument&) { return 0; }
    return 1;
}

int main()
{
    CFixture f;

    f.AddTest("TestMillimeterToMeter", TestMillimeterToMeter);
    f.AddTest("TestCentimeterToMeter", TestCentimeterToMeter);
    f.AddTest("TestDecimeterToMeter", TestDecimeterToMeter);
    f.AddTest("TestMeterToKilometer", TestMeterToKilometer);
    f.AddTest("TestNegativeInput", TestNegativeInput);
    f.AddTest("TestUnsupportedConversionType", TestUnsupportedConversionType);
    f.AddTest("TestZeroInput", TestZeroInput);

    f.AddTest("TestMilligramToGram", TestMilligramToGram);
    f.AddTest("TestGramToKilogram", TestGramToKilogram);
    f.AddTest("TestKilogramToTon", TestKilogramToTon);
    f.AddTest("TestTonToKilogram", TestTonToKilogram);
    f.AddTest("TestPoundToKilogram", TestPoundToKilogram);
    f.AddTest("TestMassNegativeInput", TestMassNegativeInput);

    f.Run();

    return 0;
}
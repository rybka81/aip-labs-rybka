#include "DbSettings.h"
#include "TempDirectory.h"

#include <boost/test/data/monomorphic.hpp>
#include <boost/test/data/test_case.hpp>
#include <boost/test/unit_test.hpp>

#include <fstream>
#include <iterator>
#include <stdexcept>

namespace bdata = boost::unit_test::data;
using NDbSettings::SDbSettings;

namespace
{
const std::vector<std::string> fixtureReplicas{"replica-a.example.test", "replica-b.example.test"};
const std::map<std::string, std::string> fixtureOptions{
    {"application_name", u8"Отчёт <данные> & \"кавычки\" 'тест'"},
    {"sslmode", "require"},
};
const bool flags[] = {false, true};
const int validSeconds[] = {0, 4294967};
const std::uint32_t expectedMilliseconds[] = {0, 4294967000u};
const int invalidSeconds[] = {-1, 4294968};

std::filesystem::path Asset(int version)
{
    return std::filesystem::path(SERIALIZATION_ASSETS_DIR) /
           ("db_settings_v" + std::to_string(version) + ".xml");
}

void WriteLegacyTimeout(const std::filesystem::path& path, int seconds)
{
    // Keep the version 1 archive intact. Only vary the value used by this test.
    std::ifstream original(Asset(1), std::ios::binary);
    BOOST_REQUIRE(original);
    std::string xml{std::istreambuf_iterator<char>(original), std::istreambuf_iterator<char>()};
    const std::string oldField = "<timeout>45</timeout>";
    const auto offset = xml.find(oldField);
    BOOST_REQUIRE(offset != std::string::npos);
    xml.replace(offset, oldField.size(), "<timeout>" + std::to_string(seconds) + "</timeout>");
    std::ofstream output(path, std::ios::binary);
    output << xml;
    output.close();
    BOOST_REQUIRE(output);
}
} // namespace

BOOST_AUTO_TEST_SUITE(DbSettingsTestSuite)

BOOST_DATA_TEST_CASE(LoadReferenceArchives, bdata::xrange(1, 5), version)
{
    SDbSettings loaded;
    loaded.replicas = {"old replica"};
    loaded.options = {{"old", "option"}};
    BOOST_REQUIRE(NDbSettings::LoadFromXml(loaded, Asset(version)));
    BOOST_TEST(loaded.host == "db.example.test");
    BOOST_TEST(loaded.port == 6432u);
    BOOST_TEST(loaded.user == "reader");
    BOOST_TEST(loaded.timeout_ms == (version < 3 ? 45000u : 45250u));
    if (version == 1)
    {
        BOOST_TEST(loaded.replicas.empty());
    }
    else
    {
        BOOST_TEST(loaded.replicas == fixtureReplicas, boost::test_tools::per_element());
    }
    if (version < 4)
    {
        BOOST_TEST(loaded.options.empty());
    }
    else
    {
        BOOST_TEST(loaded.options.size() == fixtureOptions.size());
        BOOST_TEST(loaded.options.at("application_name") == fixtureOptions.at("application_name"));
        BOOST_TEST(loaded.options.at("sslmode") == "require");
    }
}

BOOST_DATA_TEST_CASE_F(CTempDirectory, RoundTrip,
    bdata::make(flags) * bdata::make(flags) * bdata::make(flags), text, withReplicas, withOptions)
{
    SDbSettings original;
    original.host = "db<&>.example.test";
    original.port = 6543;
    original.user = u8"Пользователь \"имя\" 'роль' & <данные>";
    original.timeout_ms = 21250;
    if (withReplicas)
    {
        original.replicas = {u8"реплика-1", "replica-2<&>"};
    }
    if (withOptions)
    {
        original.options = fixtureOptions;
    }

    const auto save = text ? NDbSettings::SaveToText : NDbSettings::SaveToXml;
    const auto load = text ? NDbSettings::LoadFromText : NDbSettings::LoadFromXml;
    const auto file = File(text ? "db.txt" : "db.xml");
    BOOST_REQUIRE(save(original, file));
    SDbSettings loaded;
    BOOST_REQUIRE(load(loaded, file));
    BOOST_TEST(loaded.host == original.host);
    BOOST_TEST(loaded.port == original.port);
    BOOST_TEST(loaded.user == original.user);
    BOOST_TEST(loaded.timeout_ms == original.timeout_ms);
    BOOST_TEST(loaded.replicas == original.replicas, boost::test_tools::per_element());
    BOOST_TEST(loaded.options.size() == original.options.size());
    for (const auto& option : original.options)
    {
        const auto found = loaded.options.find(option.first);
        BOOST_REQUIRE(found != loaded.options.end());
        BOOST_TEST(found->second == option.second);
    }
}

BOOST_DATA_TEST_CASE_F(CTempDirectory, ValidLegacyTimeout,
    bdata::make(validSeconds) ^ bdata::make(expectedMilliseconds), seconds, milliseconds)
{
    const auto file = File("legacy.xml");
    WriteLegacyTimeout(file, seconds);
    SDbSettings loaded;
    BOOST_REQUIRE(NDbSettings::LoadFromXml(loaded, file));
    BOOST_TEST(loaded.timeout_ms == milliseconds);
}

BOOST_DATA_TEST_CASE_F(CTempDirectory, InvalidLegacyTimeout, bdata::make(invalidSeconds), seconds)
{
    const auto file = File("legacy.xml");
    WriteLegacyTimeout(file, seconds);
    SDbSettings loaded;
    loaded.host = "keep-me";
    BOOST_CHECK_THROW(NDbSettings::LoadFromXml(loaded, file), std::out_of_range);
    BOOST_TEST(loaded.host == "keep-me");
    BOOST_TEST(loaded.timeout_ms == 30000u);
}

BOOST_DATA_TEST_CASE_F(CTempDirectory, MissingArchive, bdata::make(flags), text)
{
    const auto load = text ? NDbSettings::LoadFromText : NDbSettings::LoadFromXml;
    SDbSettings loaded;
    loaded.host = "keep-me";
    BOOST_TEST(!load(loaded, File("missing")));
    BOOST_TEST(loaded.host == "keep-me");
}

BOOST_AUTO_TEST_SUITE_END()

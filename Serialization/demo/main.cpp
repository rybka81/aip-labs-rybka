#include "DbSettings.h"
#include "HttpServerSettings.h"
#include "Serialization.h"

#include <filesystem>
#include <iostream>

namespace
{
bool DemonstrateDbSettings()
{
    const std::filesystem::path xmlFile = "db_settings.xml";
    const std::filesystem::path textFile = "db_settings.txt";
    NDbSettings::SDbSettings settings;
    settings.host = "db.example.test";
    settings.port = 6432;
    settings.user = "reader";
    settings.timeout_ms = 45250;
    settings.replicas = {"replica-a.example.test", "replica-b.example.test"};
    settings.options = {
        {"application_name", u8"Отчёт <данные> & \"кавычки\" 'тест'"},
        {"sslmode", "require"},
    };

    if (!NDbSettings::SaveToXml(settings, xmlFile) || !NDbSettings::SaveToText(settings, textFile))
    {
        std::cerr << "Failed to write database settings\n";
        return false;
    }

    NDbSettings::SDbSettings fromXml;
    NDbSettings::SDbSettings fromText;
    if (!NDbSettings::LoadFromXml(fromXml, xmlFile) || !NDbSettings::LoadFromText(fromText, textFile))
    {
        std::cerr << "Failed to read database settings\n";
        return false;
    }

    std::cout << "DB class version " << NDbSettings::SDbSettings::ArchiveVersion << '\n';
    std::cout << "XML loaded: " << fromXml.user << '@' << fromXml.host << ':' << fromXml.port
              << ", timeout=" << fromXml.timeout_ms << " ms, replicas=" << fromXml.replicas.size()
              << ", options=" << fromXml.options.size() << '\n';
    std::cout << "Text loaded: " << fromText.user << '@' << fromText.host << ':' << fromText.port
              << ", timeout=" << fromText.timeout_ms << " ms, replicas=" << fromText.replicas.size()
              << ", options=" << fromText.options.size() << '\n';
    std::cout << "XML file: " << std::filesystem::file_size(xmlFile) << " bytes\n";
    std::cout << "Text file: " << std::filesystem::file_size(textFile) << " bytes\n";
    return true;
}
} // namespace

int main()
{
    const std::filesystem::path filePath = "settings.xml";

    const SHttpServerSettings settings("127.0.0.1", 8080, "/api", true, 45000);

    if (!NSerialization::SaveToXml(settings, filePath))
    {
        std::cerr << "Failed to save settings to " << filePath << std::endl;
        return 1;
    }

    std::cout << "Saved to " << std::filesystem::absolute(filePath) << ":" << std::endl;
    std::cout << NSerialization::ToXmlString(settings) << std::endl;

    SHttpServerSettings loaded;
    if (!NSerialization::LoadFromXml(loaded, filePath))
    {
        std::cerr << "Failed to load settings from " << filePath << std::endl;
        return 1;
    }

    std::cout << "Loaded: "
              << "ip=" << loaded.ip
              << " port=" << loaded.port
              << " prefix=" << loaded.prefix
              << " use_ssl=" << std::boolalpha << loaded.use_ssl
              << " timeout_ms=" << loaded.timeout_ms << std::endl;
    return DemonstrateDbSettings() ? 0 : 1;
}

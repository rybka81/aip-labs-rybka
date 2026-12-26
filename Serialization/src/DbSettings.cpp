#include "DbSettings.h"

#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/xml_iarchive.hpp>
#include <boost/archive/xml_oarchive.hpp>

#include <fstream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace NDbSettings
{
namespace
{
template <class Archive>
bool Save(const SDbSettings& settings, const std::filesystem::path& path)
{
    std::ofstream stream(path, std::ios::binary | std::ios::trunc);
    if (!stream)
    {
        return false;
    }
    {
        Archive archive(stream);
        archive << boost::serialization::make_nvp("db_settings", settings);
    }
    stream.close();
    return static_cast<bool>(stream);
}

template <class Archive>
bool Load(SDbSettings& settings, const std::filesystem::path& path)
{
    std::ifstream stream(path, std::ios::binary);
    if (!stream)
    {
        return false;
    }
    SDbSettings loaded;
    {
        Archive archive(stream);
        archive >> boost::serialization::make_nvp("db_settings", loaded);
    }
    settings = std::move(loaded);
    return true;
}
} // namespace

std::uint32_t SDbSettings::MillisecondsFromSeconds(int seconds)
{
    constexpr std::uint32_t scale = 1000;
    if (seconds < 0 ||
        static_cast<std::uint64_t>(seconds) > std::numeric_limits<std::uint32_t>::max() / scale)
    {
        throw std::out_of_range("Legacy timeout cannot be represented in milliseconds");
    }
    return static_cast<std::uint32_t>(seconds) * scale;
}

bool SaveToXml(const SDbSettings& settings, const std::filesystem::path& path)
{
    return Save<boost::archive::xml_oarchive>(settings, path);
}

bool LoadFromXml(SDbSettings& settings, const std::filesystem::path& path)
{
    return Load<boost::archive::xml_iarchive>(settings, path);
}

bool SaveToText(const SDbSettings& settings, const std::filesystem::path& path)
{
    return Save<boost::archive::text_oarchive>(settings, path);
}

bool LoadFromText(SDbSettings& settings, const std::filesystem::path& path)
{
    return Load<boost::archive::text_iarchive>(settings, path);
}
} // namespace NDbSettings

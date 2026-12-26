#pragma once

#include <boost/archive/archive_exception.hpp>
#include <boost/serialization/access.hpp>
#include <boost/serialization/map.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/serialization/version.hpp>

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace NDbSettings
{
struct SDbSettings
{
    static constexpr unsigned ArchiveVersion = 4;

    std::string host;
    std::uint16_t port = 5432;
    std::string user;
    std::uint32_t timeout_ms = 30000;
    std::vector<std::string> replicas;
    std::map<std::string, std::string> options;

private:
    friend class boost::serialization::access;

    static std::uint32_t MillisecondsFromSeconds(int seconds);

    template <class Archive>
    void serialize(Archive& archive, unsigned version)
    {
        if (version > ArchiveVersion)
        {
            throw boost::archive::archive_exception(
                boost::archive::archive_exception::unsupported_class_version);
        }
        archive & BOOST_SERIALIZATION_NVP(host);
        archive & BOOST_SERIALIZATION_NVP(port);
        archive & BOOST_SERIALIZATION_NVP(user);
        if (Archive::is_loading::value && version < 3)
        {
            int timeout = 0;
            archive & BOOST_SERIALIZATION_NVP(timeout);
            timeout_ms = MillisecondsFromSeconds(timeout);
        }
        else
        {
            archive & BOOST_SERIALIZATION_NVP(timeout_ms);
        }
        if (version >= 2)
        {
            archive & BOOST_SERIALIZATION_NVP(replicas);
        }
        if (version >= 4)
        {
            archive & BOOST_SERIALIZATION_NVP(options);
        }
    }
};

bool SaveToXml(const SDbSettings& settings, const std::filesystem::path& path);
bool LoadFromXml(SDbSettings& settings, const std::filesystem::path& path);
bool SaveToText(const SDbSettings& settings, const std::filesystem::path& path);
bool LoadFromText(SDbSettings& settings, const std::filesystem::path& path);
} // namespace NDbSettings

BOOST_CLASS_VERSION(NDbSettings::SDbSettings, NDbSettings::SDbSettings::ArchiveVersion)

#pragma once

#include <boost/archive/archive_exception.hpp>
#include <boost/serialization/access.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/vector.hpp>
#include <boost/serialization/version.hpp>

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace NDbSettings
{
struct SDbSettings
{
    static constexpr unsigned ArchiveVersion = 2;

    std::string host;
    std::uint16_t port = 5432;
    std::string user;
    int timeout = 30;
    std::vector<std::string> replicas;

private:
    friend class boost::serialization::access;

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
        archive & BOOST_SERIALIZATION_NVP(timeout);
        if (version >= 2)
        {
            archive & BOOST_SERIALIZATION_NVP(replicas);
        }
    }
};

bool SaveToXml(const SDbSettings& settings, const std::filesystem::path& path);
bool LoadFromXml(SDbSettings& settings, const std::filesystem::path& path);
bool SaveToText(const SDbSettings& settings, const std::filesystem::path& path);
bool LoadFromText(SDbSettings& settings, const std::filesystem::path& path);
} // namespace NDbSettings

BOOST_CLASS_VERSION(NDbSettings::SDbSettings, NDbSettings::SDbSettings::ArchiveVersion)

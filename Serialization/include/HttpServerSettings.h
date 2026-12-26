#pragma once

#include <cstdint>
#include <string>
#include <utility>

#include <boost/archive/archive_exception.hpp>
#include <boost/serialization/access.hpp>
#include <boost/serialization/nvp.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/version.hpp>

struct SHttpServerSettings
{
    static constexpr unsigned ArchiveVersion = 4;

    std::string ip;
    std::uint32_t port = 0;
    std::string prefix;
    bool use_ssl = false;
    std::uint32_t timeout_ms = 30000;

    SHttpServerSettings() = default;

    SHttpServerSettings(std::string ip, std::uint32_t port, std::string prefix = {},
                        bool use_ssl = false, std::uint32_t timeout_ms = 30000)
        : ip(std::move(ip))
        , port(port)
        , prefix(std::move(prefix))
        , use_ssl(use_ssl)
        , timeout_ms(timeout_ms)
    {
    }

private:
    friend class boost::serialization::access;

    template <class Archive>
    void serialize(Archive& archive, const unsigned int version)
    {
        if (version > ArchiveVersion)
        {
            throw boost::archive::archive_exception(
                boost::archive::archive_exception::unsupported_class_version);
        }
        archive & BOOST_SERIALIZATION_NVP(ip);
        archive & BOOST_SERIALIZATION_NVP(port);
        if (version >= 2)
        {
            archive & BOOST_SERIALIZATION_NVP(prefix);
        }
        if (version >= 3)
        {
            archive & BOOST_SERIALIZATION_NVP(use_ssl);
        }
        if (version >= 4)
        {
            archive & BOOST_SERIALIZATION_NVP(timeout_ms);
        }
    }
};

BOOST_CLASS_VERSION(SHttpServerSettings, SHttpServerSettings::ArchiveVersion)

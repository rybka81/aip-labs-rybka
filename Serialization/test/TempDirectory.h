#pragma once

#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>

class CTempDirectory
{
public:
    CTempDirectory()
    {
        const auto base = std::filesystem::temp_directory_path();
        std::random_device random;
        for (int attempt = 0; attempt < 32; ++attempt)
        {
            const auto candidate = base / ("aip-serialization-" + std::to_string(random()));
            if (std::filesystem::create_directory(candidate))
            {
                directory = candidate;
                return;
            }
        }
        throw std::runtime_error("Failed to create a unique temporary directory");
    }

    CTempDirectory(const CTempDirectory&) = delete;
    CTempDirectory& operator=(const CTempDirectory&) = delete;

    ~CTempDirectory()
    {
        std::error_code ignored;
        std::filesystem::remove_all(directory, ignored);
    }

    std::filesystem::path File(const std::filesystem::path& name) const
    {
        return directory / name;
    }

private:
    std::filesystem::path directory;
};

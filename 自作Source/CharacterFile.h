#pragma once

#include <filesystem>
#include <string>

class Character;

namespace CharacterFile
{
    constexpr float kMinimumPosition = -3.0f;
    constexpr float kMaximumPosition = 3.0f;
    constexpr float kMinimumRotation = -180.0f;
    constexpr float kMaximumRotation = 180.0f;
    constexpr float kMinimumScale = 0.1f;
    constexpr float kMaximumScale = 2.0f;

    std::filesystem::path GetDefaultPath();
    bool Save(const Character& character, const std::filesystem::path& path, std::string& message);
    bool Load(Character& character, const std::filesystem::path& path, std::string& message);
}

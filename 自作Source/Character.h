#pragma once

#include <array>
#include <cstddef>

#include "CharacterPart.h"
#include "../Core/Transform.h"

class Character
{
public:
    Character();

    Transform& GetTransform();
    const Transform& GetTransform() const;

    CharacterPart& GetPart(CharacterPartType type);
    const CharacterPart& GetPart(CharacterPartType type) const;

    std::array<CharacterPart, static_cast<std::size_t>(CharacterPartType::Count)>& GetParts();
    const std::array<CharacterPart, static_cast<std::size_t>(CharacterPartType::Count)>& GetParts() const;

private:
    static constexpr std::size_t kPartCount = static_cast<std::size_t>(CharacterPartType::Count);

    Transform m_transform;
    std::array<CharacterPart, kPartCount> m_parts;
};

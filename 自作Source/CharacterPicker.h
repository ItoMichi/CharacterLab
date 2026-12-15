#pragma once

#include <glm/glm.hpp>

class Camera;
class Character;
class CharacterPart;

enum class CharacterCubeFace
{
    Front,
    Back,
    Left,
    Right,
    Top,
    Bottom
};

struct CharacterHitResult
{
    //パーツはCharacterが所有
    CharacterPart* part = nullptr;
    CharacterCubeFace face = CharacterCubeFace::Front;
    glm::vec3 worldPosition = glm::vec3(0.0f);
    glm::vec3 localPosition = glm::vec3(0.0f);
    glm::vec2 atlasUv = glm::vec2(0.0f);
    float distance = 0.0f;

    bool IsHit() const
    {
        return part != nullptr;
    }
};

class CharacterPicker
{
public:
    CharacterHitResult Pick(Character& character, const Camera& camera, const glm::vec2& mousePosition, int screenWidth, int screenHeight) const;
};

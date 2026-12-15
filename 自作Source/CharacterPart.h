#pragma once

#include <glm/glm.hpp>

#include "../Core/Transform.h"
#include "../Graphics/PaintTexture.h"

enum class CharacterPartType
{
    Head,
    Body,
    LeftArm,
    RightArm,
    LeftLeg,
    RightLeg,
    Count
};

class CharacterPart
{
public:
    explicit CharacterPart(CharacterPartType type);

    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::vec3& rotationDegrees);
    void SetScale(const glm::vec3& scale);
    void SetColor(const glm::vec3& color);

    CharacterPartType GetType() const;
    const glm::vec3& GetColor() const;

    PaintTexture& GetPaintTexture();
    const PaintTexture& GetPaintTexture() const;

    glm::mat4 GetModelMatrix(const Transform& parentTransform) const;

    const glm::vec3& GetPosition() const;
    const glm::vec3& GetRotation() const;
    const glm::vec3& GetScale() const;

private:
    CharacterPartType m_type;
    Transform m_transform;
    glm::vec3 m_color = glm::vec3(1.0f);
    PaintTexture m_paintTexture;
};

#include "CharacterPart.h"

CharacterPart::CharacterPart(CharacterPartType type) : m_type(type)
{
}

void CharacterPart::SetPosition(const glm::vec3& position)
{
    m_transform.SetPosition(position);
}

void CharacterPart::SetRotation(const glm::vec3& rotationDegrees)
{
    m_transform.SetRotation(rotationDegrees);
}

void CharacterPart::SetScale(const glm::vec3& scale)
{
    m_transform.SetScale(scale);
}

void CharacterPart::SetColor(const glm::vec3& color)
{
    m_color = color;
}

CharacterPartType CharacterPart::GetType() const
{
    return m_type;
}

const glm::vec3& CharacterPart::GetColor() const
{
    return m_color;
}

PaintTexture& CharacterPart::GetPaintTexture()
{
    return m_paintTexture;
}

const PaintTexture& CharacterPart::GetPaintTexture() const
{
    return m_paintTexture;
}

glm::mat4 CharacterPart::GetModelMatrix(const Transform& parentTransform) const
{
    return parentTransform.GetModelMatrix() * m_transform.GetModelMatrix();
}

const glm::vec3& CharacterPart::GetPosition() const
{
    return m_transform.GetPosition();
}

const glm::vec3& CharacterPart::GetRotation() const
{
    return m_transform.GetRotation();
}

const glm::vec3& CharacterPart::GetScale() const
{
    return m_transform.GetScale();
}

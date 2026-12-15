#pragma once

#include <glm/glm.hpp>

class Transform
{
public:
    void SetPosition(const glm::vec3& position);
    void SetRotation(const glm::vec3& rotationDegrees);
    void SetScale(const glm::vec3& scale);

    const glm::vec3& GetPosition() const;
    const glm::vec3& GetRotation() const;
    const glm::vec3& GetScale() const;

    glm::mat4 GetModelMatrix() const;

private:
    glm::vec3 m_position = glm::vec3(0.0f);
    glm::vec3 m_rotationDegrees = glm::vec3(0.0f);
    glm::vec3 m_scale = glm::vec3(1.0f);
};

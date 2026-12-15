#include "Transform.h"

#include <glm/gtc/matrix_transform.hpp>

void Transform::SetPosition(const glm::vec3& position)
{
    m_position = position;
}

void Transform::SetRotation(const glm::vec3& rotationDegrees)
{
    m_rotationDegrees = rotationDegrees;
}

void Transform::SetScale(const glm::vec3& scale)
{
    m_scale = scale;
}

const glm::vec3& Transform::GetPosition() const
{
    return m_position;
}

const glm::vec3& Transform::GetRotation() const
{
    return m_rotationDegrees;
}

const glm::vec3& Transform::GetScale() const
{
    return m_scale;
}

glm::mat4 Transform::GetModelMatrix() const
{
    //移動行列を適用
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, m_position);

    //回転行列を適用
    model = glm::rotate(model, glm::radians(m_rotationDegrees.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(m_rotationDegrees.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(m_rotationDegrees.z), glm::vec3(0.0f, 0.0f, 1.0f));

    //拡縮行列を適用
    model = glm::scale(model, m_scale);

    return model;
}

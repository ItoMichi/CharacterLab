#pragma once

#include <glm/glm.hpp>

class Camera;
class Mesh;
class ShaderProgram;
class Texture;
class Transform;
struct DirectionalLight;

class Renderer
{
public:
    void Draw(const Mesh& mesh, const ShaderProgram& shaderProgram, const Texture& texture, const Transform& transform, const Camera& camera, const DirectionalLight& light, const glm::vec3& objectColor, float aspectRatio) const;
    void Draw(const Mesh& mesh, const ShaderProgram& shaderProgram, const Texture& texture, const glm::mat4& modelMatrix, const Camera& camera, const DirectionalLight& light, const glm::vec3& objectColor, float aspectRatio) const;
};

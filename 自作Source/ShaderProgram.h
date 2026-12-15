#pragma once

#include <glad/glad.h>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

class ShaderProgram
{
public:
    ShaderProgram(const char* vertexShaderSource, const char* fragmentShaderSource);
    ~ShaderProgram();

    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;

    ShaderProgram(ShaderProgram&& other) noexcept;
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;

    void Use() const;

    void SetFloat(const char* name, float value) const;
    void SetInt(const char* name, int value) const;
    void SetMat3(const char* name, const glm::mat3& matrix) const;
    void SetMat4(const char* name, const glm::mat4& matrix) const;
    void SetVec2(const char* name, const glm::vec2& vector) const;
    void SetVec3(const char* name, const glm::vec3& vector) const;

private:
    GLuint CompileShader(GLenum shaderType, const char* shaderSource) const;

    GLuint m_programId = 0;
};
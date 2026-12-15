#pragma once

#include <glad/glad.h>

#include <memory>

#include "IndexBuffer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"

class Mesh
{
public:
    Mesh(const float* vertices, GLsizeiptr vertexDataSize, const unsigned int* indices, GLsizei indexCount);
    ~Mesh() = default;

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    Mesh(Mesh&& other) noexcept = default;
    Mesh& operator=(Mesh&& other) noexcept = default;

    void Bind() const;
    GLsizei GetIndexCount() const;

private:
    VertexArray m_vertexArray;
    std::unique_ptr<VertexBuffer> m_vertexBuffer;
    std::unique_ptr<IndexBuffer> m_indexBuffer;
};

#pragma once

#include <glad/glad.h>

class IndexBuffer
{
public:
    IndexBuffer(const unsigned int* data, GLsizei count);
    ~IndexBuffer();

    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer& operator=(const IndexBuffer&) = delete;

    IndexBuffer(IndexBuffer&& other) noexcept;
    IndexBuffer& operator=(IndexBuffer&& other) noexcept;

    void Bind() const;
    void Unbind() const;
    GLsizei GetCount() const;

private:
    GLuint m_bufferId = 0;
    GLsizei m_count = 0;
};

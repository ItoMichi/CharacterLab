#include "Mesh.h"

#include <memory>

Mesh::Mesh(const float* vertices, GLsizeiptr vertexDataSize, const unsigned int* indices, GLsizei indexCount)
{
    //VAOと頂点バッファ設定
    m_vertexArray.Bind();
    m_vertexBuffer = std::make_unique<VertexBuffer>(vertices, vertexDataSize);

    //頂点属性設定
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<void*>(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    //インデックスバッファ設定
    m_indexBuffer = std::make_unique<IndexBuffer>(indices, indexCount);
    m_vertexArray.Unbind();
}

void Mesh::Bind() const
{
    m_vertexArray.Bind();
}

GLsizei Mesh::GetIndexCount() const
{
    return m_indexBuffer->GetCount();
}

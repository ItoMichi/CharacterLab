#include "Texture.h"

Texture::Texture(int width, int height, const unsigned char* pixelData) : m_width(width), m_height(height)
{
    //テクスチャ生成
    glGenTextures(1, &m_textureId);
    glBindTexture(GL_TEXTURE_2D, m_textureId);

    //フィルタとラップ設定
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    //テクスチャデータ転送
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixelData);
}

Texture::~Texture()
{
    if (m_textureId != 0)
    {
        glDeleteTextures(1, &m_textureId);
    }
}

Texture::Texture(Texture&& other) noexcept : m_textureId(other.m_textureId), m_width(other.m_width), m_height(other.m_height)
{
    //所有権移動
    other.m_textureId = 0;
    other.m_width = 0;
    other.m_height = 0;
}

Texture& Texture::operator=(Texture&& other) noexcept
{
    if (this == &other) {return *this;}

    //既存テクスチャ破棄
    if (m_textureId != 0)
    {
        glDeleteTextures(1, &m_textureId);
    }

    //所有権移動
    m_textureId = other.m_textureId;
    m_width = other.m_width;
    m_height = other.m_height;
    other.m_textureId = 0;
    other.m_width = 0;
    other.m_height = 0;
    return *this;
}

void Texture::Bind(unsigned int slot) const
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_textureId);
}

void Texture::Update(const unsigned char* pixelData)
{
    //テクスチャ更新
    glBindTexture(GL_TEXTURE_2D, m_textureId);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_width, m_height, GL_RGBA, GL_UNSIGNED_BYTE, pixelData);
}

int Texture::GetWidth() const
{
    return m_width;
}

int Texture::GetHeight() const
{
    return m_height;
}

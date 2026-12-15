#pragma once

#include <glad/glad.h>

class Texture
{
public:
    Texture(int width, int height, const unsigned char* pixelData);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void Bind(unsigned int slot = 0) const;
    void Update(const unsigned char* pixelData);

    int GetWidth() const;
    int GetHeight() const;

private:
    GLuint m_textureId = 0;
    int m_width = 0;
    int m_height = 0;
};

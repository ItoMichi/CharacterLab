#pragma once

#include <vector>

#include "Texture.h"

class PaintTexture
{
public:
    static constexpr int kFaceResolution = 128;
    static constexpr int kAtlasColumns = 3;
    static constexpr int kAtlasRows = 2;
    static constexpr int kWidth = kFaceResolution * kAtlasColumns;
    static constexpr int kHeight = kFaceResolution * kAtlasRows;

    PaintTexture();

    PaintTexture(const PaintTexture&) = delete;
    PaintTexture& operator=(const PaintTexture&) = delete;

    PaintTexture(PaintTexture&& other) noexcept = default;
    PaintTexture& operator=(PaintTexture&& other) noexcept = default;

    void Upload();
    void Clear();

    Texture& GetTexture();
    const Texture& GetTexture() const;

    std::vector<unsigned char>& GetPixels();
    const std::vector<unsigned char>& GetPixels() const;

private:
    std::vector<unsigned char> m_pixels;
    Texture m_texture;
};

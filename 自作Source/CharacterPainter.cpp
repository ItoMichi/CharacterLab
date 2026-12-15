#include "CharacterPainter.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "CharacterPart.h"
#include "CharacterPicker.h"
#include "../Graphics/PaintTexture.h"

namespace
{
    constexpr int kMinimumBrushRadius = 1;
    constexpr int kMaximumBrushRadius = 64;
    constexpr float kBrushReferenceFaceSize = 0.75f;

    void GetFaceAtlasPosition(CharacterCubeFace face, int& column, int& row)
    {
        switch (face)
        {
        case CharacterCubeFace::Front:
            column = 0;
            row = 0;
            break;
        case CharacterCubeFace::Back:
            column = 1;
            row = 0;
            break;
        case CharacterCubeFace::Left:
            column = 2;
            row = 0;
            break;
        case CharacterCubeFace::Right:
            column = 0;
            row = 1;
            break;
        case CharacterCubeFace::Top:
            column = 1;
            row = 1;
            break;
        case CharacterCubeFace::Bottom:
            column = 2;
            row = 1;
            break;
        }
    }

    unsigned char ConvertColorToByte(float value)
    {
        const float clampedValue = std::clamp(value, 0.0f, 1.0f);
        return static_cast<unsigned char>(std::round(clampedValue * 255.0f));
    }
}

glm::vec2 CharacterPainter::GetBrushAxisScale(const CharacterPart& part, CharacterCubeFace face)
{
    //UVに対応する辺の長さ
    const glm::vec3& scale = part.GetScale();
    glm::vec2 faceSize(scale.x, scale.y);

    switch (face)
    {
    case CharacterCubeFace::Front:
    case CharacterCubeFace::Back:
        break;
    case CharacterCubeFace::Left:
    case CharacterCubeFace::Right:
        faceSize = glm::vec2(scale.z, scale.y);
        break;
    case CharacterCubeFace::Top:
    case CharacterCubeFace::Bottom:
        faceSize = glm::vec2(scale.x, scale.z);
        break;
    }

    //初期の頭のサイズが基準
    return faceSize / kBrushReferenceFaceSize;
}

void CharacterPainter::Paint(const CharacterHitResult& hitResult)
{
    if (!hitResult.IsHit()) { return; }

    //選択ツールで描画
    if (m_toolType == PaintToolType::Bucket)
    {
        FillFace(hitResult);
        return;
    }

    PaintBrush(hitResult);
}

//ブラシ補間処理
void CharacterPainter::PaintBrush(const CharacterHitResult& hitResult)
{
    PaintTexture& paintTexture = hitResult.part->GetPaintTexture();
    const glm::vec2 brushAxisScale = GetBrushAxisScale(*hitResult.part, hitResult.face);
    const bool canInterpolate = m_hasPreviousBrushPoint && m_previousPart == hitResult.part && m_previousFace == hitResult.face;

    if (canInterpolate)
    {
        //前回位置から現在位置まで補間
        const glm::vec2 textureSize(static_cast<float>(PaintTexture::kWidth), static_cast<float>(PaintTexture::kHeight));
        const glm::vec2 pixelDifference = (hitResult.atlasUv - m_previousAtlasUv) * textureSize;
        const float pixelDistance = glm::length(pixelDifference * brushAxisScale);
        const float spacing = std::max(1.0f, static_cast<float>(m_brushRadius) * 0.5f);
        const int stepCount = std::max(1, static_cast<int>(std::ceil(pixelDistance / spacing)));

        for (int step = 0; step <= stepCount; ++step)
        {
            const float interpolation = static_cast<float>(step) / static_cast<float>(stepCount);
            const glm::vec2 interpolatedUv = glm::mix(m_previousAtlasUv, hitResult.atlasUv, interpolation);
            PaintBrushStamp(paintTexture, hitResult.face, interpolatedUv, brushAxisScale);
        }
    }
    else
    {
        PaintBrushStamp(paintTexture, hitResult.face, hitResult.atlasUv, brushAxisScale);
    }

    //テクスチャ更新
    paintTexture.Upload();

    //次回補間用の情報を保存
    m_hasPreviousBrushPoint = true;
    m_previousPart = hitResult.part;
    m_previousFace = hitResult.face;
    m_previousAtlasUv = hitResult.atlasUv;
}

//ブラシ描画処理
void CharacterPainter::PaintBrushStamp(PaintTexture& paintTexture, CharacterCubeFace face, const glm::vec2& atlasUv, const glm::vec2& brushAxisScale)
{
    //対象面のアトラス位置を取得
    int column = 0;
    int row = 0;
    GetFaceAtlasPosition(face, column, row);

    //アトラスUVを面ローカルUVへ変換
    float faceU = atlasUv.x * static_cast<float>(PaintTexture::kAtlasColumns) - static_cast<float>(column);
    float faceV = atlasUv.y * static_cast<float>(PaintTexture::kAtlasRows) - static_cast<float>(row);
    faceU = std::clamp(faceU, 0.0f, 1.0f);
    faceV = std::clamp(faceV, 0.0f, 1.0f);

    //対象面の描画範囲を計算
    const int faceMinimumX = column * PaintTexture::kFaceResolution;
    const int faceMinimumY = row * PaintTexture::kFaceResolution;
    const int faceMaximumX = faceMinimumX + PaintTexture::kFaceResolution - 1;
    const int faceMaximumY = faceMinimumY + PaintTexture::kFaceResolution - 1;
    const int centerX = faceMinimumX + static_cast<int>(std::round(faceU * static_cast<float>(PaintTexture::kFaceResolution - 1)));
    const int centerY = faceMinimumY + static_cast<int>(std::round(faceV * static_cast<float>(PaintTexture::kFaceResolution - 1)));
    const float radius = static_cast<float>(m_brushRadius);
    const int radiusX = static_cast<int>(std::floor(radius / brushAxisScale.x));
    const int radiusY = static_cast<int>(std::floor(radius / brushAxisScale.y));
    const int minimumX = std::max(faceMinimumX, centerX - radiusX);
    const int maximumX = std::min(faceMaximumX, centerX + radiusX);
    const int minimumY = std::max(faceMinimumY, centerY - radiusY);
    const int maximumY = std::min(faceMaximumY, centerY + radiusY);

    //描画色を変換
    const unsigned char red = ConvertColorToByte(m_brushColor.r);
    const unsigned char green = ConvertColorToByte(m_brushColor.g);
    const unsigned char blue = ConvertColorToByte(m_brushColor.b);

    //円形ブラシを描画
    std::vector<unsigned char>& pixels = paintTexture.GetPixels();
    const float radiusSquared = radius * radius;
    for (int y = minimumY; y <= maximumY; ++y)
    {
        for (int x = minimumX; x <= maximumX; ++x)
        {
            const float offsetX = static_cast<float>(x - centerX) * brushAxisScale.x;
            const float offsetY = static_cast<float>(y - centerY) * brushAxisScale.y;
            const float distanceSquared = offsetX * offsetX + offsetY * offsetY;
            if (distanceSquared > radiusSquared) { continue; }

            const std::size_t pixelIndex = static_cast<std::size_t>((y * PaintTexture::kWidth + x) * 4);
            pixels[pixelIndex + 0] = red;
            pixels[pixelIndex + 1] = green;
            pixels[pixelIndex + 2] = blue;
            pixels[pixelIndex + 3] = 255;
        }
    }
}

void CharacterPainter::EndStroke()
{
    //補間情報をリセット
    m_hasPreviousBrushPoint = false;
    m_previousPart = nullptr;
    m_previousAtlasUv = glm::vec2(0.0f);
}

//面の塗りつぶし処理
void CharacterPainter::FillFace(const CharacterHitResult& hitResult)
{
    //対象面の描画範囲を取得
    PaintTexture& paintTexture = hitResult.part->GetPaintTexture();
    int column = 0;
    int row = 0;
    GetFaceAtlasPosition(hitResult.face, column, row);

    const int minimumX = column * PaintTexture::kFaceResolution;
    const int minimumY = row * PaintTexture::kFaceResolution;
    const int maximumX = minimumX + PaintTexture::kFaceResolution;
    const int maximumY = minimumY + PaintTexture::kFaceResolution;

    //描画色を変換
    const unsigned char red = ConvertColorToByte(m_brushColor.r);
    const unsigned char green = ConvertColorToByte(m_brushColor.g);
    const unsigned char blue = ConvertColorToByte(m_brushColor.b);

    //対象面を塗りつぶし
    std::vector<unsigned char>& pixels = paintTexture.GetPixels();
    for (int y = minimumY; y < maximumY; ++y)
    {
        for (int x = minimumX; x < maximumX; ++x)
        {
            const std::size_t pixelIndex = static_cast<std::size_t>((y * PaintTexture::kWidth + x) * 4);
            pixels[pixelIndex + 0] = red;
            pixels[pixelIndex + 1] = green;
            pixels[pixelIndex + 2] = blue;
            pixels[pixelIndex + 3] = 255;
        }
    }

    paintTexture.Upload();
}

void CharacterPainter::SetBrushColor(const glm::vec3& color)
{
    m_brushColor = glm::clamp(color, glm::vec3(0.0f), glm::vec3(1.0f));
}

void CharacterPainter::SetBrushRadius(int radius)
{
    m_brushRadius = std::clamp(radius, kMinimumBrushRadius, kMaximumBrushRadius);
}

void CharacterPainter::SetToolType(PaintToolType toolType)
{
    if (m_toolType == toolType) { return; }

    EndStroke();
    m_toolType = toolType;
}

const glm::vec3& CharacterPainter::GetBrushColor() const
{
    return m_brushColor;
}

int CharacterPainter::GetBrushRadius() const
{
    return m_brushRadius;
}

PaintToolType CharacterPainter::GetToolType() const
{
    return m_toolType;
}
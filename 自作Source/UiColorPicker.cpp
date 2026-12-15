#include "UiColorPicker.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "../Core/InputManager.h"
#include "UiRenderer.h"

UiColorPicker::UiColorPicker(const UiRect& rect) : UiElement(rect)
{
    UpdateColor();
}

void UiColorPicker::Update(const InputManager& inputManager)
{
    //入力位置と各領域を取得
    const glm::vec2& mousePosition = inputManager.GetMousePosition();
    const UiRect saturationValueRect = GetSaturationValueRect();
    const UiRect hueRect = GetHueRect();

    //ドラッグ開始
    if (inputManager.IsLeftMousePressed())
    {
        if (saturationValueRect.Contains(mousePosition))
        {
            m_isSaturationValueDragging = true;
            UpdateSaturationValue(mousePosition);
        }
        else if (hueRect.Contains(mousePosition))
        {
            m_isHueDragging = true;
            UpdateHue(mousePosition);
        }
    }

    //ドラッグ中
    if (m_isSaturationValueDragging && inputManager.IsLeftMouseDown())
    {
        UpdateSaturationValue(mousePosition);
    }
    if (m_isHueDragging && inputManager.IsLeftMouseDown())
    {
        UpdateHue(mousePosition);
    }

    //ドラッグ終了
    if (inputManager.IsLeftMouseReleased())
    {
        m_isSaturationValueDragging = false;
        m_isHueDragging = false;
    }

    //UI状態更新
    if (m_isSaturationValueDragging || m_isHueDragging)
    {
        m_state = UiState::Pressed;
    }
    else if (ContainsPoint(mousePosition))
    {
        m_state = UiState::Hover;
    }
    else
    {
        m_state = UiState::Normal;
    }
}

//カラーピッカー描画処理
void UiColorPicker::Render(const UiRenderer& uiRenderer, int screenWidth, int screenHeight) const
{
    //カラーピッカー領域描画
    const UiRect saturationValueRect = GetSaturationValueRect();
    const UiRect hueRect = GetHueRect();
    uiRenderer.DrawSaturationValue(saturationValueRect, m_hue, screenWidth, screenHeight);
    uiRenderer.DrawHueBar(hueRect, screenWidth, screenHeight);

    //彩度と明度ハンドル描画
    const float saturationHandleX = saturationValueRect.x + saturationValueRect.width * m_saturation;
    const float saturationHandleY = saturationValueRect.y + saturationValueRect.height * (1.0f - m_value);
    const UiRect saturationHandle
    {
        saturationHandleX - 3.0f,
        saturationHandleY - 3.0f,
        6.0f,
        6.0f
    };
    uiRenderer.DrawRect(saturationHandle, glm::vec3(1.0f), screenWidth, screenHeight);

    //色相ハンドル描画
    const float hueHandleY = hueRect.y + hueRect.height * m_hue;
    const UiRect hueHandle
    {
        hueRect.x - 3.0f,
        hueHandleY - 2.0f,
        hueRect.width + 6.0f,
        4.0f
    };
    uiRenderer.DrawRect(hueHandle, glm::vec3(1.0f), screenWidth, screenHeight);

    //現在色を描画
    const UiRect currentColorRect
    {
        m_rect.x,
        m_rect.y + m_rect.height - 28.0f,
        m_rect.width,
        28.0f
    };
    uiRenderer.DrawRect(currentColorRect, m_color, screenWidth, screenHeight);
}

void UiColorPicker::SetOnColorChanged(std::function<void(const glm::vec3&)> onColorChanged)
{
    m_onColorChanged = std::move(onColorChanged);
    if (m_onColorChanged)
    {
        m_onColorChanged(m_color);
    }
}

//色設定処理
void UiColorPicker::SetColor(const glm::vec3& color, bool notifyChange)
{
    const glm::vec3 limitedColor = glm::clamp(color, glm::vec3(0.0f), glm::vec3(1.0f));
    const float maximum = std::max(limitedColor.r, std::max(limitedColor.g, limitedColor.b));
    const float minimum = std::min(limitedColor.r, std::min(limitedColor.g, limitedColor.b));
    const float difference = maximum - minimum;

    m_hue = 0.0f;
    m_saturation = 0.0f;
    m_value = maximum;

    if (maximum > 0.0f)
    {
        m_saturation = difference / maximum;
    }

    if (difference > 0.0f)
    {
        if (maximum == limitedColor.r)
        {
            m_hue = (limitedColor.g - limitedColor.b) / difference;
        }
        else if (maximum == limitedColor.g)
        {
            m_hue = 2.0f + (limitedColor.b - limitedColor.r) / difference;
        }
        else
        {
            m_hue = 4.0f + (limitedColor.r - limitedColor.g) / difference;
        }

        m_hue /= 6.0f;
        if (m_hue < 0.0f)
        {
            m_hue += 1.0f;
        }
    }

    m_color = limitedColor;
    if (notifyChange && m_onColorChanged)
    {
        m_onColorChanged(m_color);
    }
}

const glm::vec3& UiColorPicker::GetColor() const
{
    return m_color;
}

void UiColorPicker::UpdateSaturationValue(const glm::vec2& mousePosition)
{
    //彩度と明度を更新
    const UiRect rect = GetSaturationValueRect();
    m_saturation = (mousePosition.x - rect.x) / rect.width;
    m_value = 1.0f - (mousePosition.y - rect.y) / rect.height;
    m_saturation = std::clamp(m_saturation, 0.0f, 1.0f);
    m_value = std::clamp(m_value, 0.0f, 1.0f);
    UpdateColor();
}

void UiColorPicker::UpdateHue(const glm::vec2& mousePosition)
{
    //色相を更新
    const UiRect rect = GetHueRect();
    m_hue = (mousePosition.y - rect.y) / rect.height;
    m_hue = std::clamp(m_hue, 0.0f, 1.0f);
    UpdateColor();
}

void UiColorPicker::UpdateColor()
{
    m_color = ConvertHsvToRgb(m_hue, m_saturation, m_value);
    if (m_onColorChanged)
    {
        m_onColorChanged(m_color);
    }
}

glm::vec3 UiColorPicker::ConvertHsvToRgb(float hue, float saturation, float value) const
{
    //HSV値をRGB変換用に計算
    const float normalizedHue = std::clamp(hue, 0.0f, 1.0f) * 6.0f;
    const float chroma = value * saturation;
    const float intermediate = chroma * (1.0f - std::abs(std::fmod(normalizedHue, 2.0f) - 1.0f));
    glm::vec3 rgb(0.0f);

    //色相領域ごとにRGBを設定
    if (normalizedHue < 1.0f)
    {
        rgb = glm::vec3(chroma, intermediate, 0.0f);
    }
    else if (normalizedHue < 2.0f)
    {
        rgb = glm::vec3(intermediate, chroma, 0.0f);
    }
    else if (normalizedHue < 3.0f)
    {
        rgb = glm::vec3(0.0f, chroma, intermediate);
    }
    else if (normalizedHue < 4.0f)
    {
        rgb = glm::vec3(0.0f, intermediate, chroma);
    }
    else if (normalizedHue < 5.0f)
    {
        rgb = glm::vec3(intermediate, 0.0f, chroma);
    }
    else
    {
        rgb = glm::vec3(chroma, 0.0f, intermediate);
    }

    const float match = value - chroma;
    return rgb + glm::vec3(match);
}

UiRect UiColorPicker::GetSaturationValueRect() const
{
    const float saturationValueWidth = m_rect.width - kHueBarWidth - kGap;

    return UiRect
    {
        m_rect.x,
        m_rect.y,
        saturationValueWidth,
        m_rect.height - 40.0f
    };
}

UiRect UiColorPicker::GetHueRect() const
{
    const UiRect saturationValueRect = GetSaturationValueRect();

    return UiRect
    {
        saturationValueRect.x + saturationValueRect.width + kGap,
        m_rect.y,
        kHueBarWidth,
        saturationValueRect.height
    };
}

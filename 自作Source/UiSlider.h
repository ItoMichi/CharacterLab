#pragma once

#include <functional>

#include <glm/glm.hpp>

#include "UiElement.h"

class UiSlider : public UiElement
{
public:
    UiSlider(const UiRect& rect, float minimumValue, float maximumValue, float initialValue);

    void Update(const InputManager& inputManager) override;
    void Render(const UiRenderer& uiRenderer, int screenWidth, int screenHeight) const override;

    void SetOnValueChanged(std::function<void(float)> onValueChanged);
    void SetValue(float value, bool notifyChange = true);

    float GetValue() const;

private:
    void UpdateValueFromMouse(float mouseX);

    float m_minimumValue = 0.0f;
    float m_maximumValue = 1.0f;
    float m_value = 0.0f;

    bool m_isDragging = false;

    std::function<void(float)> m_onValueChanged;

    glm::vec3 m_trackColor = glm::vec3(0.20f, 0.20f, 0.22f);
    glm::vec3 m_fillColor = glm::vec3(0.35f, 0.55f, 0.85f);
    glm::vec3 m_handleColor = glm::vec3(0.85f);

    static constexpr float kHandleWidth = 16.0f;
};

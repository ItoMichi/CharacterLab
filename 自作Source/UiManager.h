#pragma once

#include <memory>
#include <vector>

class InputManager;
class UiElement;
class UiRenderer;

class UiManager
{
public:
    void AddElement(std::unique_ptr<UiElement> element);
    void Update(const InputManager& inputManager);
    void Render(const UiRenderer& uiRenderer, int screenWidth, int screenHeight) const;
    bool IsMouseOverUi(const InputManager& inputManager) const;
    bool IsMouseCaptured() const;
    //UI上で始まった左ドラッグは、領域外へ移動してもUIが扱う。
    bool m_isMouseCaptured = false;
private:
    std::vector<std::unique_ptr<UiElement>> m_elements;
};

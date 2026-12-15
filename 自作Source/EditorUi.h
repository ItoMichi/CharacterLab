#pragma once

#include <array>
#include <cstddef>
#include <string>

#include "../Character/CharacterPart.h"
#include "UiManager.h"
#include "UiRenderer.h"

class Character;
class CharacterPainter;
class InputManager;
class UiButton;
class UiSlider;

class EditorUi
{
public:
    EditorUi(Character& character, CharacterPainter& characterPainter);
    ~EditorUi();

    EditorUi(const EditorUi&) = delete;
    EditorUi& operator=(const EditorUi&) = delete;
    EditorUi(EditorUi&&) = delete;
    EditorUi& operator=(EditorUi&&) = delete;

    void Update(const InputManager& inputManager, int windowWidth);
    bool IsMouseBlocked(const InputManager& inputManager, int windowWidth, int windowHeight) const;
    void Render(int windowWidth, int windowHeight) const;

private:
    enum class PartProperty
    {
        Position,
        Rotation,
        Scale
    };

    static constexpr std::size_t kPartCount = static_cast<std::size_t>(CharacterPartType::Count);
    static constexpr float kPanelWidth = 240.0f;

    void InitializeUi();
    UiSlider* AddPartSlider(PartProperty property, int axis, float minimum, float maximum);
    void SelectPart(CharacterPartType type);
    void SynchronizePartControls();
    void SetPartValue(PartProperty property, int axis, float value);
    void LayoutUi(int windowWidth);
    void ShowFileResult(const std::string& message, bool success) const;

    Character& m_character;
    CharacterPainter& m_characterPainter;
    UiRenderer m_uiRenderer;

    CharacterPartType m_selectedPart = CharacterPartType::Head;

    //UI部品はUiManagerが所有
    std::array<UiButton*, kPartCount> m_partButtons = {};
    std::array<UiSlider*, 3> m_positionSliders = {};
    std::array<UiSlider*, 3> m_rotationSliders = {};
    std::array<UiSlider*, 3> m_scaleSliders = {};
    UiButton* m_penButton = nullptr;
    UiButton* m_bucketButton = nullptr;

    int m_layoutWidth = 0;

    UiManager m_uiManager;
};

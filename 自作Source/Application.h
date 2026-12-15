#pragma once

#include "Window.h"
#include "InputManager.h"
#include "../Character/Character.h"
#include "../Character/CharacterPicker.h"
#include "../Character/CharacterPainter.h"
#include "../Graphics/Camera.h"
#include "../Graphics/DirectionalLight.h"
#include "../Graphics/Mesh.h"
#include "../Graphics/Renderer.h"
#include "../Graphics/ShaderProgram.h"
#include "../UI/EditorUi.h"

class Application
{
public:
    Application();
    ~Application();

    void Run();

private:
    void UpdateView(bool isMouseBlockedByUi);
    CharacterHitResult UpdatePainting(bool isMouseBlockedByUi, const glm::vec2& framebufferMousePosition, int framebufferWidth, int framebufferHeight);
    void RenderCharacter(const CharacterHitResult& hoverHitResult, int framebufferWidth, int framebufferHeight);

    //GPUリソースより後にWindowを破棄
    Window m_window;
    Mesh m_cubeMesh;
    ShaderProgram m_shaderProgram;
    Renderer m_renderer;
    DirectionalLight m_directionalLight;
    Character m_character;

    float m_cameraDistance = 6.0f;
    Camera m_camera;
    InputManager m_inputManager;
    CharacterPicker m_characterPicker;
    CharacterPainter m_characterPainter;

    //CharacterとPainterより先に破棄
    EditorUi m_editorUi;
};

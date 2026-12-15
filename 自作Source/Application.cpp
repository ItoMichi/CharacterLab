#include "Application.h"

#include <algorithm>
#include <cstddef>
#include <iostream>

#include "Timer.h"
#include "../Graphics/CubeMesh.h"
#include "../Graphics/CharacterShaderSource.h"
#include "../Graphics/PaintTexture.h"

namespace
{
    constexpr int kWindowWidth = 1280;
    constexpr int kWindowHeight = 720;
    constexpr float kCharacterRotationSensitivity = 0.3f;
    constexpr float kMinimumCameraDistance = 3.0f;
    constexpr float kMaximumCameraDistance = 10.0f;
    constexpr float kZoomSensitivity = 0.5f;

    enum class PaintPreviewMode
    {
        None = 0,
        Brush = 1,
        Face = 2
    };
}

Application::Application()
    : m_window(kWindowWidth, kWindowHeight, "Character Lab"),
    m_cubeMesh(CreateCubeMesh()),
    m_shaderProgram(CharacterShaderSource::kVertex, CharacterShaderSource::kFragment),
    m_camera(glm::vec3(0.0f, 0.3f, m_cameraDistance), glm::vec3(0.0f, 0.3f, 0.0f)),
    m_inputManager(m_window.GetNativeHandle()),
    m_editorUi(m_character, m_characterPainter)
{
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << "\n";

    m_shaderProgram.Use();
    const glm::vec2 atlasGrid(static_cast<float>(PaintTexture::kAtlasColumns), static_cast<float>(PaintTexture::kAtlasRows));
    m_shaderProgram.SetVec2("atlasGrid", atlasGrid);

    m_directionalLight.direction = glm::vec3(-0.5f, -1.0f, -0.3f);
    m_directionalLight.color = glm::vec3(1.0f);
    m_character.GetTransform().SetRotation(glm::vec3(0.0f, 20.0f, 0.0f));
    m_characterPainter.SetBrushColor(glm::vec3(1.0f, 0.0f, 0.0f));
    m_characterPainter.SetBrushRadius(10);
}

Application::~Application() = default;

//メインループ処理
void Application::Run()
{
    Timer timer;
    glEnable(GL_DEPTH_TEST);

    while (!m_window.ShouldClose())
    {
        timer.Tick();
        m_window.PollEvents();
        if (m_window.ShouldClose()) { break; }

        m_inputManager.Update();

        int windowWidth = 0;
        int windowHeight = 0;
        m_window.GetWindowSize(windowWidth, windowHeight);

        int framebufferWidth = 0;
        int framebufferHeight = 0;
        m_window.GetFramebufferSize(framebufferWidth, framebufferHeight);

        m_editorUi.Update(m_inputManager, windowWidth);

        if (m_window.IsMinimized() || windowWidth <= 0 || windowHeight <= 0 || framebufferWidth <= 0 || framebufferHeight <= 0)
        {
            m_characterPainter.EndStroke();
            m_window.WaitEvents();
            continue;
        }

        const bool isMouseBlockedByUi = m_editorUi.IsMouseBlocked(m_inputManager, windowWidth, windowHeight);
        UpdateView(isMouseBlockedByUi);

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const glm::vec2& mousePosition = m_inputManager.GetMousePosition();
        const float framebufferScaleX = static_cast<float>(framebufferWidth) / static_cast<float>(windowWidth);
        const float framebufferScaleY = static_cast<float>(framebufferHeight) / static_cast<float>(windowHeight);
        const glm::vec2 framebufferMousePosition(mousePosition.x * framebufferScaleX, mousePosition.y * framebufferScaleY);

        const CharacterHitResult hoverHitResult = UpdatePainting(isMouseBlockedByUi, framebufferMousePosition, framebufferWidth, framebufferHeight);

        glViewport(0, 0, framebufferWidth, framebufferHeight);
        RenderCharacter(hoverHitResult, framebufferWidth, framebufferHeight);
        m_editorUi.Render(windowWidth, windowHeight);
        m_window.SwapBuffers();
    }
}

void Application::UpdateView(bool isMouseBlockedByUi)
{
    const float scrollDelta = m_inputManager.GetScrollDelta();

    if (scrollDelta != 0.0f && !isMouseBlockedByUi)
    {
        m_cameraDistance -= scrollDelta * kZoomSensitivity;
        m_cameraDistance = std::clamp(m_cameraDistance, kMinimumCameraDistance, kMaximumCameraDistance);
        m_camera.SetPosition(glm::vec3(0.0f, 0.3f, m_cameraDistance));
    }

    if (m_inputManager.IsRightMouseDown() && !isMouseBlockedByUi)
    {
        const glm::vec2 mouseDelta = m_inputManager.GetMouseDelta();
        glm::vec3 rotation = m_character.GetTransform().GetRotation();
        rotation.y += mouseDelta.x * kCharacterRotationSensitivity;
        rotation.x += mouseDelta.y * kCharacterRotationSensitivity;
        rotation.x = glm::clamp(rotation.x, -80.0f, 80.0f);
        m_character.GetTransform().SetRotation(rotation);
    }
}

CharacterHitResult Application::UpdatePainting(bool isMouseBlockedByUi, const glm::vec2& framebufferMousePosition, int framebufferWidth, int framebufferHeight)
{
    CharacterHitResult hoverHitResult;

    if (!isMouseBlockedByUi && !m_inputManager.IsRightMouseDown())
    {
        hoverHitResult = m_characterPicker.Pick(m_character, m_camera, framebufferMousePosition, framebufferWidth, framebufferHeight);
    }

    if (hoverHitResult.IsHit())
    {
        bool shouldPaint = false;

        if (m_characterPainter.GetToolType() == PaintToolType::Pen)
        {
            shouldPaint = m_inputManager.IsLeftMouseDown();
        }
        else
        {
            shouldPaint = m_inputManager.IsLeftMousePressed();
        }

        if (shouldPaint)
        {
            m_characterPainter.Paint(hoverHitResult);
        }
    }

    if (!m_inputManager.IsLeftMouseDown() || !hoverHitResult.IsHit() || isMouseBlockedByUi || m_inputManager.IsRightMouseDown())
    {
        m_characterPainter.EndStroke();
    }

    return hoverHitResult;
}

//キャラクター描画処理
void Application::RenderCharacter(const CharacterHitResult& hoverHitResult, int framebufferWidth, int framebufferHeight)
{
    const float aspectRatio = static_cast<float>(framebufferWidth) / static_cast<float>(framebufferHeight);
    const std::array<CharacterPart, static_cast<std::size_t>(CharacterPartType::Count)>& parts = m_character.GetParts();

    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        const CharacterPart& part = parts[i];
        const glm::mat4 modelMatrix = part.GetModelMatrix(m_character.GetTransform());
        m_shaderProgram.Use();

        PaintPreviewMode previewMode = PaintPreviewMode::None;
        glm::vec2 brushAxisScale(1.0f);

        if (hoverHitResult.IsHit() && hoverHitResult.part == &part)
        {
            if (m_characterPainter.GetToolType() == PaintToolType::Pen)
            {
                previewMode = PaintPreviewMode::Brush;
                brushAxisScale = CharacterPainter::GetBrushAxisScale(part, hoverHitResult.face);
            }
            else
            {
                previewMode = PaintPreviewMode::Face;
            }
        }

        m_shaderProgram.SetInt("paintPreviewMode", static_cast<int>(previewMode));
        m_shaderProgram.SetVec2("paintPreviewUv", hoverHitResult.atlasUv);
        m_shaderProgram.SetVec2("brushAxisScale", brushAxisScale);
        m_shaderProgram.SetFloat("paintPreviewRadius", static_cast<float>(m_characterPainter.GetBrushRadius()));
        m_shaderProgram.SetVec3("paintPreviewColor", m_characterPainter.GetBrushColor());
        m_shaderProgram.SetVec2("paintTextureSize", glm::vec2(static_cast<float>(PaintTexture::kWidth), static_cast<float>(PaintTexture::kHeight)));

        m_renderer.Draw(m_cubeMesh, m_shaderProgram, part.GetPaintTexture().GetTexture(), modelMatrix, m_camera, m_directionalLight, part.GetColor(), aspectRatio);
    }
}
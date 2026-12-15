#pragma once

struct GLFWwindow;

class Window
{
public:
    Window(int width, int height, const char* title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    bool ShouldClose() const;
    bool IsMinimized() const;

    void PollEvents() const;
    void WaitEvents() const;
    void SwapBuffers() const;
    void GetWindowSize(int& width, int& height) const;
    void GetFramebufferSize(int& width, int& height) const;

    GLFWwindow* GetNativeHandle() const;

private:
    GLFWwindow* m_window = nullptr;
};

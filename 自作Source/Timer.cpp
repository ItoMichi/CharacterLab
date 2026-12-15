#include "Timer.h"

#include <GLFW/glfw3.h>

Timer::Timer() : m_previousTime(glfwGetTime())
{
}

void Timer::Tick()
{
    //経過時間を更新
    const double currentTime = glfwGetTime();
    m_deltaTime = static_cast<float>(currentTime - m_previousTime);
    m_previousTime = currentTime;
}

float Timer::GetDeltaTime() const
{
    return m_deltaTime;
}

#ifndef WINDOW_H
#define WINDOW_H

#include<cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#pragma once
class CViewport
{
public:
    void Initialize();
    int32_t Run();
    int32_t Finalize();
    GLFWwindow* GetGLFWWindow() const { return m_pWindow; }

private:
    GLFWwindow* m_pWindow = nullptr;
};


#endif // !WINDOW_H
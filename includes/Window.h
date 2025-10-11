#ifndef WINDOW_H
#define WINDOW_H

#include<cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#pragma once
class CWindow
{
public:
    void Initialize();
    int32_t Run();
    int32_t Finalize();
    GLFWwindow* GetGLFWWindow() const { return pWindow; }

private:
    GLFWwindow* pWindow = nullptr;
};


#endif // !WINDOW_H
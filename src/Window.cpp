#include "../Window.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void CWindow::Initialize(void)
{
	glfwInit(); //API Init

	//Configurations
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

int32_t CWindow::Run(void)
{
    pWindow = glfwCreateWindow(1700, 900, "ProjectX", nullptr, nullptr);
    if (pWindow == nullptr)
    {
        std::cerr << "ERROR 1: Window Creation failed!" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(pWindow);
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "ERROR 2: Glad Binding failed!" << std::endl;
        glfwTerminate();
        return -2;
    }

    return 0;
}

int32_t CWindow::Finalize(void)
{
    glfwDestroyWindow(pWindow);
	glfwTerminate(); //API Fin
	return 0;
}

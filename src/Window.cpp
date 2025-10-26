#include "../Window.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

/// <summary>
/// Initilization for being able to create a window.
/// </summary>
void CWindow::Initialize(void)
{
    //Initialize the GLFW library in order for it to work
	glfwInit(); 

	//Configurations to be able to use OpenGL version 4.5
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);

    //Use the core profile of OpenGL
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

/// <summary>
/// Creation of the window that will be used. 
/// </summary>
int32_t CWindow::Run(void)
{
    //Create the application window with an own name
    pWindow = glfwCreateWindow(1700, 900, "ProjectX", nullptr, nullptr);

    //Errorhandling if window failed to be created
    if (pWindow == nullptr)
    {
        std::cerr << "ERROR 1: Window Creation failed!" << std::endl;
        glfwTerminate();
        return -1;
    }

    //The created window gets the needed active OpenGL context
    glfwMakeContextCurrent(pWindow);

    //If possible, use glad to load OpenGL functions
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "ERROR 2: Glad Binding failed!" << std::endl;
        glfwTerminate();
        return -2;
    }

    return 0;
}

/// <summary>
/// Clean up by destroying window and ending GLFW.
/// </summary>
int32_t CWindow::Finalize(void)
{
    //Destroy the created window
    glfwDestroyWindow(pWindow);
    //End the GLFW library 
	glfwTerminate(); 
	return 0;
}

#include "../Viewport.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "../ErrorHandler.h"

/// <summary>
/// Initilization for being able to create a window.
/// </summary>
void CViewport::Initialize(void)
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
int32_t CViewport::CreateWindow(void)
{
    //Create the application window with an own name
    m_pWindow = glfwCreateWindow(1700, 900, "3D-ModelViewer", nullptr, nullptr);

    //Errorhandling if window failed to be created
    if (m_pWindow == nullptr)
    {
        CErrorHandler::ErrorMessage(4, "Window creation has failed!");
        glfwTerminate();
        return -4;
    }

    //The created window gets the needed active OpenGL context
    glfwMakeContextCurrent(m_pWindow);

    //If possible, use glad to load OpenGL functions
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        CErrorHandler::ErrorMessage(5, "Glad couldn't be used!");
        glfwTerminate();
        return -5;
    }
    return 0;
}

/// <summary>
/// Clean up by destroying window and ending GLFW.
/// </summary>
int32_t CViewport::Finalize(void)
{
    //Destroy the created window
    glfwDestroyWindow(m_pWindow);
    //End the GLFW library 
	glfwTerminate(); 
	return 0;
}

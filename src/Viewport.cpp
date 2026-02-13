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
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, M_I_VALUE_FOUR);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, M_I_VALUE_FIVE);

    //Use the core profile of OpenGL
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

/// <summary>
/// Creation of the window that will be used. 
/// </summary>
int32_t CViewport::CreateWindow(void)
{
    //Create the application window with an own name
    m_pWindow = glfwCreateWindow(M_I_VALUE_ONE_SEVEN_ZERO_ZERO, 
    M_I_VALUE_NINEHUNDRED, M_S_MDLVWER_CMD, nullptr, nullptr);

    //Errorhandling if window failed to be created
    if (m_pWindow == nullptr)
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_FOUR, M_S_WNDWFLD_CMD);
        glfwTerminate();
        return M_I_ERROR_FOUR;
    }

    //The created window gets the needed active OpenGL context
    glfwMakeContextCurrent(m_pWindow);

    //If possible, use glad to load OpenGL functions
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_FIVE, M_S_GLADERR_CMD);
        glfwTerminate();
        return M_I_ERROR_FIVE;
    }
    return M_I_VALUE_ZERO;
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
	return M_I_VALUE_ZERO;
}

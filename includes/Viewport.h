/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Viewport.h
* Date   : 02.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the creation managing and 
* destruction of the OpenGL window.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 02.10.2025 NM Created
******************************************************************************/

#ifndef WINDOW_H
#define WINDOW_H

#include<string>
#include<cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
using namespace std;

#pragma once
class CViewport
{
public:
    void Initialize();
    int32_t CreateWindow();
    int32_t Finalize();
    GLFWwindow* GetGLFWWindow() const { return m_pWindow; }

private:

    /// <summary>
    /// Pointer for the GLFW window.
    /// </summary>
    GLFWwindow* m_pWindow = nullptr;

    /// <summary>
    /// The text displays:
    /// </summary>
    const char* M_S_MDLVWER_CMD = ("3D-ModelViewer");
    const string M_S_WNDWFLD_CMD = string("Window creation has failed!");
    const string M_S_GLADERR_CMD = string("Glad couldn't be used!");

    /// <summary>
    /// For the value 0.
    /// </summary>
    const int32_t M_I_VALUE_ZERO = 0;
    /// <summary>
    /// For the value 4.
    /// </summary>
    const int32_t M_I_VALUE_FOUR = 4;
    /// <summary>
    /// For the value 5.
    /// </summary>
    const int32_t M_I_VALUE_FIVE = 5;
    /// <summary>
    /// For the value 900.
    /// </summary>
    const int32_t M_I_VALUE_NINEHUNDRED = 900;
    /// <summary>
    /// For the value 1700.
    /// </summary>
    const int32_t M_I_VALUE_ONE_SEVEN_ZERO_ZERO = 1700;

    //The numbers for the Errors:
    const static int32_t M_I_MESSAGE_FOUR = 4;
    const static int32_t M_I_ERROR_FOUR = -4;
    const static int32_t M_I_MESSAGE_FIVE = 5;
    const static int32_t M_I_ERROR_FIVE = -5;
};


#endif // !WINDOW_H
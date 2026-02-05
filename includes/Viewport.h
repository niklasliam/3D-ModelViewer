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

#include<cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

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
};


#endif // !WINDOW_H
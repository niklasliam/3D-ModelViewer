/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Light.h
* Date   : 22.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the light source and light cube, by initializing
* shaders and meshes, as well as rendering the light source and updating the
* lighting informations for the main shader.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 22.10.2025 NM Created
******************************************************************************/

#ifndef LIGHT_H
#define LIGHT_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Mesh.h"
#include "Camera.h"
#include <string>
#include <cstdint>
using namespace std;

#pragma once
class CLight
{
public:
    void Initialize();
    int32_t RenderAndUpdate(CShader& a_mainShader, CCamera& a_camera, int32_t a_screenWidth, int32_t a_screenHeight);
    void Finalize();

private:

    /// <summary>
    /// Position of the light source.
    /// </summary>
    glm::vec3 m_LightPos = glm::vec3(0.0f,0.0f,0.0f);

    /// <summary>
    /// Pointer for the shader object.
    /// </summary>
    CShader* m_pLightShader = nullptr;

    /// <summary>
    /// Pointer for the mesh object.
    /// </summary>
    CMesh* m_pLightCube = nullptr;

    /// <summary>
    /// The text displays:
    /// </summary>
    const string M_S_SHDRVRT_CMD = string("../shaders/light.vert");
    const string M_S_SHDRFRG_CMD = string("../shaders/light.frag");
    const char* M_S_LGHTPOS_CMD = ("lightPos");
    const char* M_S_VIEWPOS_CMD = ("viewPos");
    const char* M_S_LGHTCLR_CMD = ("lightColor");
    const char* M_S_MODEL_CMD = ("model");
    const char* M_S_VIEW_CMD = ("view");
    const char* M_S_PROJCT_CMD = ("projection");
    const string M_S_LGHTSHD_CMD = string("Light shader is invalid!");
    const string M_S_CMPLGHT_CMD = string("Couldn't compile light shader ID!");
    const string M_S_DRWLGHT_CMD = string("Couldn't draw light cube with light shader");
};

#endif // !LIGHT_H

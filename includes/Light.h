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
    bool Initialize();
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

    /// <summary>
    /// For the value 0.
    /// </summary>
    const int32_t M_I_VALUE_ZERO = 0;
    /// <summary>
    /// For the value 1.
    /// </summary>
    const static int32_t M_I_VALUE_ONE = 1;
    /// <summary>
    /// Default value for the light x position.
    /// </summary>
    const float M_F_LIGHT_X_POSITION = 1.2f;
    /// <summary>
    /// Default value for the light y position.
    /// </summary>
    const float M_F_LIGHT_Y_POSITION = 1.0f;
    /// <summary>
    /// Default value for the light y position.
    /// </summary>
    const float M_F_LIGHT_Z_POSITION = 2.0f;
    /// <summary>
    /// For the float value 1.
    /// </summary>
    const float M_I_FLOAT_VALUE_ONE = 1.0f;
    /// <summary>
    /// For the float value 0.1.
    /// </summary>
    const float M_I_FLOAT_VALUE_ZERO_ONE = 0.1f;
    /// <summary>
    /// For the float value 0.2.
    /// </summary>
    const float M_I_FLOAT_VALUE_ZERO_TWO = 0.2f;
    /// <summary>
    /// For the float value 100.
    /// </summary>
    const float M_I_FLOAT_VALUE_HUNDRED = 100.0f;

    //The numbers for the Errors:
    const static int32_t M_I_MESSAGE_THIRTY = 30;
    const static int32_t M_I_ERROR_THIRTY = -30;
    const static int32_t M_I_MESSAGE_THIRTYONE = 31;
    const static int32_t M_I_ERROR_THIRTYONE = -31;
    const static int32_t M_I_MESSAGE_THIRTYTWO = 32;
    const static int32_t M_I_ERROR_THIRTYTWO = -32;
};

#endif // !LIGHT_H

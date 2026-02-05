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
#include <cstdint>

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
};

#endif // !LIGHT_H

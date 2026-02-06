/*****************************************************************************
* Project: 3D-ModelViewer
* File   : SkyBox.h
* Date   : 25.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for creating, rendering and managing the skybox.
* 
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 25.10.2025 NM Created
******************************************************************************/

#ifndef SKYBOX_H
#define SKYBOX_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Shader.h"
#include "Camera.h"
#include <cstdint>

#pragma once
class CSkyBox
{
public:
	void Initialize(void);
	void Render(CShader& a_shader, const CCamera& a_camera, GLuint a_cubemapTexture, int32_t a_screenWidth, int32_t a_screenHeight);
	void Finalize(void);

private:

	/// <summary>
	/// Vertex array object for skybox.
	/// </summary>
	uint32_t m_iVAO = 0;
	/// <summary>
	/// Vertex buffer object for skybox.
	/// </summary>
	uint32_t m_iVBO = 0;
	/// <summary>
	/// Element buffer object for skybox.
	/// </summary>
	uint32_t m_iEBO = 0;

	/// <summary>
	/// Vertex data for skybox.
	/// </summary>
	std::vector<float> m_fSkyboxVertices;
	/// <summary>
	/// Indices for skybox and rendering.
	/// </summary>
	std::vector<uint32_t> m_iSkyboxIndices;

	const char* M_S_VIEW_CMD = ("view");
	const char* M_S_PROJCT_CMD = ("projection");
	const char* M_S_SKYBOX_CMD = ("skybox");
};


#endif // !SKYBOX_H
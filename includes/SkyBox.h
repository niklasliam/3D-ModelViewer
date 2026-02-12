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
	std::vector<float> m_fSkyboxVertices
	{
	 -1.0f, -1.0f, -1.0f,
	  1.0f, -1.0f, -1.0f,
	  1.0f,  1.0f, -1.0f,
	 -1.0f,  1.0f, -1.0f,
	 -1.0f, -1.0f,  1.0f,
	  1.0f, -1.0f,  1.0f,
	  1.0f,  1.0f,  1.0f,
	 -1.0f,  1.0f,  1.0f
	};

	/// <summary>
	/// Indices for skybox and rendering.
	/// </summary>
	std::vector<uint32_t> m_iSkyboxIndices =
	{
		//Back
		0,1,2,2,3,0,
		//Front
		4,5,6,6,7,4,
		//Left
		0,4,7,7,3,0,
		//Right
		1,5,6,6,2,1,
		//Bottom
		0,1,5,5,4,0,
		//Top
		3,2,6,6,7,3
	};

	const char* M_S_VIEW_CMD = ("view");
	const char* M_S_PROJCT_CMD = ("projection");
	const char* M_S_SKYBOX_CMD = ("skybox");

	/// <summary>
	/// For the value 0.
	/// </summary>
	const int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32_t M_I_VALUE_ONE = 1;
	/// <summary>
	/// For the value 3.
	/// </summary>
	const int32_t M_I_VALUE_THREE = 3;
	/// <summary>
	/// For the value 0.1.
	/// </summary>
	const float M_I_VALUE_ZERO_ONE = 0.1f;
	/// <summary>
	/// For the value 100.
	/// </summary>
	const float M_I_VALUE_HUNDRED = 100.0f;
	/// <summary>
	/// For the offset of the current binded elemnt buffer
	/// </summary>
	inline static constexpr const void* DRAW_OFFSET_ZERO = nullptr;
};


#endif // !SKYBOX_H
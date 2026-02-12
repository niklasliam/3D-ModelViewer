/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Mesh.h
* Date   : 02.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the saving, rendering and configuring of
* the objects (3D). It manages vertex data, indices, VAO, VBO, EBO for
* the main as well as the lighting object.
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

#ifndef MESH_H
#define MESH_H

#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdint>

#pragma once
class CMesh
{
public:
	void Initialize(void);
	void RenderAndConfigure(void);
	void CreateLightCube(void);
	void RenderAndConfigureLightCube(void);
	void Finalize(void);

private:

	/// <summary>
	/// Vertex data of the main object.
	/// Every vertex consists of 11 floats.
	/// </summary>
	std::vector<float> m_fVertices =
	{
		//Back 
		-0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f,

		//Front 
		-0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 0.0f, 1.0f,   0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   0.0f, 1.0f, 1.0f,   1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,

		//Left 
		-0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.0f, 1.0f, 1.0f,   0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.5f, 1.0f, 1.0f,   1.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 0.5f, 1.0f,   1.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 0.0f, 1.0f,   0.0f, 1.0f,

		//Right 
		 0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.5f, 0.0f,   0.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.5f, 0.5f,   1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 1.0f, 0.5f,   1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.0f, 0.5f,   0.0f, 1.0f,

		 //Bottom
		 -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   0.5f, 0.5f, 0.5f,   0.0f, 0.0f,
		  0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   0.5f, 0.5f, 1.0f,   1.0f, 0.0f,
		  0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 0.5f, 1.0f,   1.0f, 1.0f,
		 -0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 0.5f, 0.5f,   0.0f, 1.0f,

		 //Top 
		 -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   0.5f, 1.0f, 0.5f,   0.0f, 0.0f,
		  0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 1.0f, 0.5f,   1.0f, 0.0f,
		  0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,
		 -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   0.5f, 1.0f, 1.0f,   0.0f, 1.0f
	};

	/// <summary>
	/// Vertex data of the lighting object.
	/// </summary>
	std::vector<float> m_fLightVertices
	{
	-0.5f, -0.5f, -0.5f,
	 0.5f, -0.5f, -0.5f,
	 0.5f,  0.5f, -0.5f,
	-0.5f,  0.5f, -0.5f,
	-0.5f, -0.5f,  0.5f,
	 0.5f, -0.5f,  0.5f,
	 0.5f,  0.5f,  0.5f,
	-0.5f,  0.5f,  0.5f
	};

	/// <summary>
	/// Indices for the main object.
	/// </summary>
	std::vector<uint32_t> m_iIndices =
	{
		//Back
		0, 1, 2, 2, 3, 0,
		//Front
		4, 5, 6, 6, 7, 4,
		//Left
		8, 9,10,10,11, 8,
		//Right
	   12,13,14,14,15,12,
	   //Bottom
	   16,17,18,18,19,16,
	   //Top
	   20,21,22,22,23,20
	};

	/// <summary>
	/// Indices for the lighting object.
	/// </summary>
	std::vector<uint32_t> m_iLightIndices =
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

	/// <summary>
	/// Vertex array object for the main object.
	/// </summary>
	uint32_t m_iVAO = 0;
	/// <summary>
	/// Vertex buffer object for the main object.
	/// </summary>
	uint32_t m_iVBO = 0;
	/// <summary>
	/// Element buffer object for the main object.
	/// </summary>
	uint32_t m_iEBO = 0;
	/// <summary>
	/// Vertex array object for the lighting object.
	/// </summary>
	uint32_t m_iLightVAO = 0;
	/// <summary>
	/// Vertex buffer object for the lighting object.
	/// </summary>
	uint32_t m_iLightVBO = 0;
	/// <summary>
	/// Element buffer object for the lighting object.
	/// </summary>
	uint32_t m_iLightEBO = 0;

	/// <summary>
	/// For the value 0.
	/// </summary>
	const int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32_t M_I_VALUE_ONE = 1;
	/// <summary>
	/// For the value 2.
	/// </summary>
	const int32_t M_I_VALUE_TWO = 2;
	/// <summary>
	/// For the value 3.
	/// </summary>
	const int32_t M_I_VALUE_THREE = 3;
	/// <summary>
	/// For the value 6.
	/// </summary>
	const int32_t M_I_VALUE_SIX = 6;
	/// <summary>
	/// For the value 9.
	/// </summary>
	const int32_t M_I_VALUE_NINE = 9;
	/// <summary>
	/// For the value 11.
	/// </summary>
	const int32_t M_I_VALUE_ELEVEN = 11;
	/// <summary>
	/// For the offset of the current binded elemnt buffer
	/// </summary>
	inline static constexpr const void* DRAW_OFFSET_ZERO = nullptr;
};


#endif // !MESH_H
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
	/// </summary>
	std::vector<float> m_fVertices;
	/// <summary>
	/// Vertex data of the lighting object.
	/// </summary>
	std::vector<float> m_fLightVertices;

	/// <summary>
	/// Indices for the main object.
	/// </summary>
	std::vector<uint32_t> m_iIndices;
	/// <summary>
	/// Indices for the lighting object.
	/// </summary>
	std::vector<uint32_t> m_iLightIndices;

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
};


#endif // !MESH_H
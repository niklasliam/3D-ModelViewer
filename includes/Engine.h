/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Engine.h
* Date   : 02.10.2025
* Author : Niklas Mosbach
*
* Description:
* This is the main class, for the engine. It manages, window, camera, shader,
* meshes, textures, skybox, lighting and transformation. It impliments the
* main loop, input and cleanup. This is the heart of the brain.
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

#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "Viewport.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "Transform.h"
#include "Camera.h"
#include "SkyBox.h"
#include "Light.h"
#include <cstdint>

#pragma once
class CEngine
{
public:
	int32_t Initialize(void);
	int32_t Run(void);
	int32_t Finalize(void);
	/// <summary>
	/// Return the current camera.
	/// </summary>
	/// <returns>Current camera</returns>
	CCamera* GetCamera() const { return m_pCamera; }

private:

	/// <summary>
	/// Status of the engine.
	/// </summary>
	bool m_bIsRunning = false;

	/// <summary>
	/// Width of the window.
	/// </summary>
	int32_t m_iScreenWidth = 0;
	/// <summary>
	/// Width of the height.
	/// </summary>
	int32_t	m_iScreenHeight = 0;
	/// <summary>
	/// Time for the current frame.
	/// </summary>
	double m_fCurrentFrame = 0;
	/// <summary>
	/// Time between current and last frame.
	/// </summary>
	float m_fDeltaTime = 0;
	/// <summary>
	/// Time of the last frame.
	/// </summary>
	double m_fLastFrame = 0;

	/// <summary>
	/// Uniform ID for first shader texture.
	/// </summary>
	int32_t m_iFirstTexture = 0;
	/// <summary>
	/// Uniform ID for second shader texture.
	/// </summary>
	int32_t m_iSecondTexture = 0;
	/// <summary>
	/// Uniform ID for shader object color.
	/// </summary>
	int32_t m_iObjectColor = 0;
	/// <summary>
	/// ID for skybox texture.
	/// </summary>
	uint32_t m_iSkyboxTexture = 0;

	/// <summary>
	/// Viewport pointer.
	/// </summary>
	CViewport* m_pViewport = nullptr;
	/// <summary>
	/// Shader pointer.
	/// </summary>
	CShader* m_pShader = nullptr;
	/// <summary>
	/// Mesh pointer.
	/// </summary>
	CMesh* m_pMesh = nullptr;
	/// <summary>
	/// Textures pointer.
	/// </summary>
	CTexture* m_pTexture = nullptr;
	/// <summary>
	/// Transform pointer.
	/// </summary>
	CTransform* m_pTransform = nullptr;
	/// <summary>
	/// Camera pointer.
	/// </summary>
	CCamera* m_pCamera = nullptr;
	/// <summary>
	/// Skybox pointer.
	/// </summary>
	CSkyBox* m_pSkybox = nullptr;
	/// <summary>
	/// Skyboxshader pointer.
	/// </summary>
	CShader* m_pSkyBoxShader = nullptr;
	/// <summary>
	/// Light pointer.
	/// </summary>
	CLight* m_pLight = nullptr;

	static void MouseCallback(GLFWwindow* a_window, double a_xposition, double a_yposition);
	static void FramebufferSizeCallback(GLFWwindow* a_window, int32_t a_width, int32_t a_height);
};

#endif // !VIEWPORT_H

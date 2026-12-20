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
#include <string>
#include <cstdint>
using namespace std;

#pragma once
class CEngine
{
public:
	int32_t Initialize(void);
	int32_t Run(bool testFrame = false);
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

	/// <summary>
	/// The text displays:
	/// </summary>
	const string M_S_INIVIEW_CMD = string("Couldn't initialize Viewport!");
	const string M_S_RUNVIEW_CMD = string("Viewport wasn't able to run!");
	const string M_S_SHDRVRT_CMD = string("../shaders/default.vert");
	const string M_S_SHDRFRG_CMD = string("../shaders/default.frag");
	const string M_S_MAINSHD_CMD = string("Failed to load main object shader!");
	const string M_S_INISHDR_CMD = string("Couldn't initialize shader!");
	const string M_S_INIMESH_CMD = string("Couldn't initialize mesh!");
	const string M_S_INILGHT_CMD = string("Couldn't initialize light!");
	const string M_S_SKBXVRT_CMD = string("../shaders/skybox.vert");
	const string M_S_SKBXFRG_CMD = string("../shaders/skybox.frag");
	const string M_S_SKBXSHD_CMD = string("Failed to load skybox shader!");
	const string M_S_INISKBX_CMD = string("Couldn't initialize skybox shader!");
	const string M_S_INISKYB_CMD = string("Couldn't initialize skybox!");
	const string M_S_SKBXTXT_CMD = string("Couldn't load skybox texture!");
	const string M_S_INITTXT_CMD = string("Couldn't initialize the texture!");
	const string M_S_INITRNS_CMD = string("Couldn't initialize the transform!");
	const string M_S_GLFWWND_CMD = string("Couldn't fetch GLFWWindow!");
	const string M_S_INITCAM_CMD = string("Couldn't initialize Camera!");
	const string M_S_RUNSKBX_CMD = string("Couldn't run the skybox!");
	const string M_S_RUNTEXT_CMD = string("Couldn't run the texture!");
	const char* M_S_TEXTUONE_CMD = ("ourTexture1");
	const char* M_S_TEXTUTWO_CMD = ("ourTexture2");
	const char* M_S_TEXTOBJT_CMD = ("objectColor");
	const string M_S_RUNCAME_CMD = string("Couldn't run the camera!");
	const string M_S_RUNTRNS_CMD = string("Couldn't run the transform!");
	const string M_S_RUNMESH_CMD = string("Couldn't run the mesh!");
	const string M_S_RUNLGHT_CMD = string("Couldn't run light");

	/// <summary>
	/// For the value 0.
	/// </summary>
	const static int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const static int32_t M_I_VALUE_ONE = 1;

	//The numbers for the Errors:
	const static int32_t M_I_MESSAGE_TWO = 2;
	const static int32_t M_I_ERROR_TWO = -2;
	const static int32_t M_I_MESSAGE_THREE = 3;
	const static int32_t M_I_ERROR_THREE = -3;
	const static int32_t M_I_MESSAGE_SIX = 6;
	const static int32_t M_I_ERROR_SIX = -6;
	const static int32_t M_I_MESSAGE_NINE = 9;
	const static int32_t M_I_ERROR_NINE = -9;
	const static int32_t M_I_MESSAGE_ELEVEN = 11;
	const static int32_t M_I_ERROR_ELEVEN = -11;
	const static int32_t M_I_MESSAGE_TWELVE = 12;
	const static int32_t M_I_ERROR_TWELVE = -12;
	const static int32_t M_I_MESSAGE_THIRTEEN = 13;
	const static int32_t M_I_ERROR_THIRTEEN = -13;
	const static int32_t M_I_MESSAGE_FOURTEEN = 14;
	const static int32_t M_I_ERROR_FOURTEEN = -14;
	const static int32_t M_I_MESSAGE_FIFTEEN = 15;
	const static int32_t M_I_ERROR_FIFTEEN = -15;
	const static int32_t M_I_MESSAGE_SEVENTEEN = 17;
	const static int32_t M_I_ERROR_SEVENTEEN = -17;
	const static int32_t M_I_MESSAGE_TWENTY = 20;
	const static int32_t M_I_ERROR_TWENTY = -20;
	const static int32_t M_I_MESSAGE_TWENTYONE = 21;
	const static int32_t M_I_ERROR_TWENTYONE = -21;
	const static int32_t M_I_MESSAGE_TWENTYTWO = 22;
	const static int32_t M_I_ERROR_TWENTYTWO = -22;
	const static int32_t M_I_MESSAGE_TWENTYTHREE = 23;
	const static int32_t M_I_ERROR_TWENTYTHREE = -23;
	const static int32_t M_I_MESSAGE_TWENTYFOUR = 24;
	const static int32_t M_I_ERROR_TWENTYFOUR = -24;
	const static int32_t M_I_MESSAGE_TWENTYFIVE = 25;
	const static int32_t M_I_ERROR_TWENTYFIVE = -25;
	const static int32_t M_I_MESSAGE_TWENTYSIX = 26;
	const static int32_t M_I_ERROR_TWENTYSIX = -26;
	const static int32_t M_I_MESSAGE_TWENTYSEVEN = 27;
	const static int32_t M_I_ERROR_TWENTYSEVEN = -27;
	const static int32_t M_I_MESSAGE_TWENTYEIGHT = 28;
	const static int32_t M_I_ERROR_TWENTYEIGHT = -28;
	const static int32_t M_I_MESSAGE_TWENTYNINE = 29;
	const static int32_t M_I_ERROR_TWENTYNINE = -29;
	const static int32_t M_I_MESSAGE_THIRTYTHREE = 33;
	const static int32_t M_I_ERROR_THIRTYTHREE = -33;
};

#endif // !VIEWPORT_H

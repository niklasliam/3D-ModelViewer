/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Tetxture.h
* Date   : 05.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for loading, configuring and activatingthe textures.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 05.10.2025 NM Created
******************************************************************************/

#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
#include <vector>
#include <cstdint>
using namespace std;

#pragma once
class CTexture
{
public:
	int32_t Initialize(void);
	void ActivateTextures(void);
	void Finalize(void);
	int32_t LoadSkybox(void);

private:

	/// <summary>
	/// First texture (2D) for object.
	/// </summary>
	uint32_t m_iFirstTexture = 0;
	/// <summary>
	/// Second texture (2D) for object.
	/// </summary>
	uint32_t m_iSecondTexture = 0;
	/// <summary>
	/// Texture for skybox.
	/// </summary>
	uint32_t m_iSkyboxTexture = 0;

	/// <summary>
	/// Width of current texture.
	/// </summary>
	int32_t m_iWidth = 0;
	/// <summary>
	/// Height of current texture.
	/// </summary>
	int32_t m_iHeight = 0;
	/// <summary>
	/// Number of color channels for current textures.
	/// </summary>
	int32_t m_iChannels = 0;

	/// <summary>
	/// Data for first texture.
	/// </summary>
	unsigned char* m_cFirstTextureData = { 0 };
	/// <summary>
	/// Data for second texture.
	/// </summary>
	unsigned char* m_cSecondTextureData = { 0 };
	/// <summary>
	/// Data for skybox texture.
	/// </summary>
	unsigned char* m_cSkyboxTextureData = { 0 };

	/// <summary>
	/// A list with the 6 texture files in order.
	/// </summary>
	std::vector<std::string>  m_faces =
	{
		"../textures/skybox/right.jpg",
		"../textures/skybox/left.jpg",
		"../textures/skybox/top.jpg",
		"../textures/skybox/bottom.jpg",
		"../textures/skybox/front.jpg",
		"../textures/skybox/back.jpg"
	};

	/// <summary>
	/// The text displays:
	/// </summary>
	const char* M_S_CONTXT_CMD = ("../textures/container.jpg");
	const char* M_S_AWETXT_CMD = ("../textures/awesomeface.png");
	const string M_S_FRSTTXT_CMD = string("Couldn't load first texture!");
	const string M_S_SCNDTXT_CMD = string("Couldn't load the second texture!");
	const string M_S_INISKBX_CMD = string("Couldn't initialize skybox shader!");

	/// <summary>
	/// For the value 0.
	/// </summary>
	const int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32_t M_I_VALUE_ONE = 1;
	/// <summary>
	/// For the value 4.
	/// </summary>
	const int32_t M_I_VALUE_FOUR = 4;

	//The numbers for the Errors:
	const static int32_t M_I_MESSAGE_SIXTEEN = 16;
	const static int32_t M_I_ERROR_SIXTEEN = -16;
	const static int32_t M_I_MESSAGE_EIGHTTEEN = 18;
	const static int32_t M_I_ERROR_EIGHTTEEN = -18;
	const static int32_t M_I_MESSAGE_NINETEEN = 19;
	const static int32_t M_I_ERROR_NINETEEN = -19;
};

#endif // !TEXTURE_H
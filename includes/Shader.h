/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Shader.h
* Date   : 02.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for loading, compiling and linking the vertex- and 
* fragment shader. It manages the shader ID's and shader program.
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

#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdint>
#include <iostream>
#include <string>
using namespace std;

#pragma once
class CShader
{
public:
	int32_t Initialize(void);
	void Activate(void) const;
	bool LoadFromFiles(const std::string& a_vertexPath, const std::string& a_fragmentPath);
	void Finalize(void);
	unsigned int GetProgramID() const;

private:
	/// <summary>
	/// ID of fragment shader.
	/// </summary>
	int32_t m_iFragmentShader = 0;
	/// <summary>
	/// ID of vertex shader.
	/// </summary>
	int32_t m_iVertexShader = 0;
	/// <summary>
	/// ID of shader program.
	/// </summary>
	int32_t m_iShaderProgram = 0;

	/// <summary>
	/// For checking the success of linking and compiling shaders.
	/// </summary>
	int32_t m_iSuccess = 0;

	/// <summary>
	/// Info log for compiling and linking errors.
	/// </summary>
	char m_cInfoLog[512] = { 0 };

	/// <summary>
	/// Load the details of text data into string. 
	/// </summary>
	/// <param name="a_path">The path for the data</param>
	/// <returns>The data contains as string</returns>
	std::string LoadFile(const std::string& a_path);

	/// <summary>
	/// The text displays:
	/// </summary>
	const string M_S_VRTSHDR_CMD = string("Vertex Shader Compile Failed!");
	const string M_S_FRGSHDR_CMD = string("Fragment Shader Compile Failed!");
	const string M_S_LNKSHDR_CMD = string("Linking shader program was unsuccessfull!");

	const int32_t M_I_INFO_LOG_VALUE = 512;
	const int32_t M_I_VALUE_ONE = 1;
	const int32_t M_I_VALUE_ZERO = 0;

	//The numbers for the Errors:
	const static int32_t M_I_MESSAGE_SEVEN = 7;
	const static int32_t M_I_ERROR_SEVEN = -7;
	const static int32_t M_I_MESSAGE_EIGHT = 8;
	const static int32_t M_I_ERROR_EIGHT = -8;
	const static int32_t M_I_MESSAGE_TEN = 10;
	const static int32_t M_I_ERROR_TEN = -10;
};


#endif // !SHADER_H
/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Transform.h
* Date   : 16.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for calculating and managing model, 
* view and projection matrixes. 
* 
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 16.10.2025 NM Created
******************************************************************************/

#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Camera.h"
#include <cstdint>

#pragma once
class CTransform
{
public:
	void Initialize(void);
	void Calculate(const CShader& shader, const CCamera& camera);

private:

	/// <summary>
	/// The transformation matrix.
	/// </summary>
	glm::mat4 m_trans = glm::mat4(0);
	/// <summary>
	/// The model matrix for the object.
	/// </summary>
	glm::mat4 m_model = glm::mat4(0);
	/// <summary>
	/// The view matrix of the camera.
	/// </summary>
	glm::mat4 m_view = glm::mat4(0);
	/// <summary>
	/// The projection matrix for the perspective.
	/// </summary>
	glm::mat4 m_projection = glm::mat4(0);

	/// <summary>
	/// The window width.
	/// </summary>
	int32_t m_iWidth = 0;
	/// <summary>
	/// The window height.
	/// </summary>
	int32_t m_iHeight = 0;
	/// <summary>
	/// The calculated frame values.
	/// </summary>
	float m_fAspect = 0;

	const char* M_S_MODEL_CMD = ("model");
	const char* M_S_VIEW_CMD = ("view");
	const char* M_S_PROJCT_CMD = ("projection");

	/// <summary>
	/// For the value 0.
	/// </summary>
	const int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 600.
	/// </summary>
	const int32_t M_I_VALUE_SIXHUNDRED = 600;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32_t M_I_VALUE_EIGHTHUNDRED = 800;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const int32_t M_I_VALUE_ONE = 1;
	/// <summary>
	/// For the float value 0.
	/// </summary>
	const float M_I_FLOAT_VALUE_ZERO = 0.0f;
	/// <summary>
	/// For the float value 0.1.
	/// </summary>
	const float M_I_FLOAT_VALUE_ZERO_ONE = 0.1f;
	/// <summary>
	/// For the float value 0.5.
	/// </summary>
	const float M_I_FLOAT_VALUE_ZERO_FIVE = 0.5f;
	/// <summary>
	/// For the float value 1.
	/// </summary>
	const float M_I_FLOAT_VALUE_ONE = 1.0f;
	/// <summary>
	/// For the float value 45.
	/// </summary>
	const float M_I_FLOAT_VALUE_FOUR_FIVE = 45.0f;
	/// <summary>
	/// For the float value 50.
	/// </summary>
	const float M_I_FLOAT_VALUE_FIFTY = 50.0f;
	/// <summary>
	/// For the float value 100.
	/// </summary>
	const float M_I_FLOAT_VALUE_HUNDRED = 100.0f;
};


#endif // !TRANSFORM_H
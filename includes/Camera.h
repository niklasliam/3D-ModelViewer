/*****************************************************************************
* Project: 3D-ModelViewer
* File   : Camera.h
* Date   : 16.10.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the logic of the camera of the model viewer.
* It handles the movement of the camera, view matrix calculations and handles
* input processing.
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

#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#pragma once
class CCamera
{
public:
	void Initialize(GLFWwindow* a_window);
	void MoveCamera(float a_deltaTime);
	glm::mat4 GetViewMatrix() const;
	void ProcessMouseMovement(float a_xposition, float a_yposition);
	GLFWwindow* GetWindow() const { return m_pWindow; }
	float GetFieldOfView() const { return m_fFOV; }
	glm::vec3 GetPosition() const { return m_cameraPos; }

private:

	/// <summary>
	/// Current camera position.
	/// </summary>
	glm::vec3 m_cameraPos = glm::vec3(0.0f, 0.0f, 0.0f);
	/// <summary>
	/// Camera view direction.
	/// </summary>
	glm::vec3 m_cameraFront = glm::vec3(0.0f, 0.0f, 0.0f);
	/// <summary>
	/// Camera "up" vector.
	/// </summary>
	glm::vec3 m_cameraUp = glm::vec3(0.0f, 0.0f, 0.0f);
	/// <summary>
	/// Temporary dircection vector for view direction calculation.
	/// </summary>
	glm::vec3 m_front = glm::vec3(0.0f, 0.0f, 0.0f);
	/// <summary>
	/// Camera view matrix (result of position and view direction).
	/// </summary>
	glm::mat4 m_view = glm::mat4(0.0f);

	/// <summary>
	/// Movement speed of camera.
	/// </summary>
	float m_fSpeed = 0;
	/// <summary>
	/// Rotation around y-axis.
	/// </summary>
	float m_fYaw = 0;
	/// <summary>
	/// Rotation around x-axis.
	/// </summary>
	float m_fPitch = 0;
	/// <summary>
	/// Last caught curser x position.
	/// </summary>
	float m_fLastX = 0;
	/// <summary>
	/// Last caught curser y position.
	/// </summary>
	float m_fLastY = 0;
	/// <summary>
	/// To check if curser movement is processed for the first time.
	/// </summary>
	bool m_bFirstMouse = true;
	/// <summary>
	/// Sensitivity of curser, for camera rotation. 
	/// </summary>
	float m_fSensitivity = 0;
	/// <summary>
	/// Camera movement per frame.
	/// </summary>
	float m_fVelocity = 0;
	/// <summary>
	/// Curser movement of x-axis, since last frame.
	/// </summary>
	float m_fXoffset = 0;
	/// <summary>
	/// Curser movement of y-axis, since last frame.
	/// </summary>
	float m_fYoffset = 0;
	/// <summary>
	/// Field of view from camera.
	/// </summary>
	float m_fFOV = 0;

	/// <summary>
	/// Pointer for the GLFW window
	/// </summary>
	GLFWwindow* m_pWindow = nullptr;
};


#endif // !CAMERA_H
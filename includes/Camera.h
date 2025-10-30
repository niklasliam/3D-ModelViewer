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
	void Run(float a_deltaTime);
	glm::mat4 GetViewMatrix() const;
	void ProcessMouseMovement(float a_xposition, float a_yposition);
	void Finalize(void);
	GLFWwindow* GetWindow() const { return m_pWindow; }
	float GetFOV() const { return m_fFOV; }
	glm::vec3 GetPosition() const { return m_cameraPos; }

private:
	glm::vec3 m_cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); 
	glm::vec3 m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 m_front = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::mat4 m_view = glm::mat4(0.0f);
	float m_fSpeed = 2.5f;
	GLFWwindow* m_pWindow = nullptr;
	float m_fYaw = -90.0f;
	float m_fPitch = 0.0f;
	float m_fLastX = 1700.0f / 2.0f;
	float m_fLastY = 900.0f / 2.0f;
	bool m_bFirstMouse = true;
	float m_fSensitivity = 0.1f;
	float m_fVelocity = 0;
	float m_fXoffset = 0;
	float m_fYoffset = 0;
	float m_fFOV = 45.0f;
};


#endif // !CAMERA_H
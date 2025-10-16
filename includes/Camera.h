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
	void Initialize(GLFWwindow* window);
	void Run(float deltaTime);
	glm::mat4 GetViewMatrix() const;
	void ProcessMouseMovement(float xpos, float ypos);
	void Finalize(void);
	GLFWwindow* GetWindow() const { return m_window; }

private:
	glm::vec3 m_cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); 
	glm::vec3 m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::mat4 m_view;
	float m_speed = 2.5f;
	GLFWwindow* m_window = nullptr;

	// Yaw / Pitch
	float m_yaw = -90.0f;
	float m_pitch = 0.0f;

	// Maus
	float m_lastX = 1700.0f / 2.0f;
	float m_lastY = 900.0f / 2.0f;
	bool m_firstMouse = true;
	float m_sensitivity = 0.1f;
};


#endif // !CAMERA_H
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
	void Finalize(void);

private:
	glm::vec3 m_cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f); 
	glm::vec3 m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::mat4 m_view;
	float m_speed = 2.5f;
	GLFWwindow* m_window = nullptr;
};


#endif // !CAMERA_H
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
	void Run(const CShader& shader, const CCamera& camera);
	void Finalize(void);

private:
	glm::mat4 m_trans = glm::mat4(0);
	glm::mat4 m_model = glm::mat4(0);
	glm::mat4 m_view = glm::mat4(0);
	glm::mat4 m_projection = glm::mat4(0);
	int32_t m_iWidth = 0;
	int32_t m_iHeight = 0;
	float m_fAspect = 0;
};


#endif // !TRANSFORM_H
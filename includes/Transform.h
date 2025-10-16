#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Camera.h"

#pragma once
class CTransform
{
public:
	void Initialize(void);
	void Run(const CShader& shader, const CCamera& camera);
	void Finalize(void);

private:
	glm::mat4 trans = glm::mat4(0);
	float width;
	float height;
};


#endif // !TRANSFORM_H
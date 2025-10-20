#ifndef SKYBOX_H
#define SKYBOX_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>

#pragma once
class CSkyBox
{
public:
	void Initialize(void);
	void Run(void);
	void Finalize(void);

private:
	unsigned int m_VAO = 0;
	unsigned int m_VBO = 0;
};


#endif // !SKYBOX_H
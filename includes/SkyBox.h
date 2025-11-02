#ifndef SKYBOX_H
#define SKYBOX_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Shader.h"
#include "Camera.h"
#include <cstdint>

#pragma once
class CSkyBox
{
public:
	void Initialize(void);
	void Run(CShader& a_shader, const CCamera& a_camera, GLuint a_cubemapTexture, int32_t a_screenWidth, int32_t a_screenHeight);
	void Finalize(void);

private:
	uint32_t m_iVAO = 0;
	uint32_t m_iVBO = 0;
	uint32_t m_iEBO = 0;
	std::vector<float> m_fSkyboxVertices;
	std::vector<uint32_t> m_iSkyboxIndices;
};


#endif // !SKYBOX_H
#ifndef LIGHT_H
#define LIGHT_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Shader.h"
#include "Mesh.h"
#include "Camera.h"
#include <cstdint>

#pragma once
class CLight
{
public:
    void Initialize();
    int32_t Run(CShader& a_mainShader, CCamera& a_camera, int32_t a_screenWidth, int32_t a_screenHeight);
    void Finalize();

private:
    glm::vec3 m_LightPos = glm::vec3(0.0f,0.0f,0.0f);
    CShader* m_pLightShader = nullptr;
    CMesh* m_pLightCube = nullptr;
};

#endif // !LIGHT_H

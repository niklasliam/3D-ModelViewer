#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "Window.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "Transform.h"
#include "Camera.h"
#include "SkyBox.h"

#pragma once
class CViewport
{
public:
	void Initialize(void);
	int Run(void);
	int Finalize(void);

	CCamera* GetCamera() { return m_pCamera; }
private:
	bool m_bIsRunning = false;
	int m_iCheck = 0;
	int m_iScreenWidth = 0;
	int	m_iScreenHeight = 0;
	float m_fCurrentFrame = 0;
	float m_fDeltaTime = 0;
	float m_fLastFrame = 0.0f;
	int m_iFirstTexture = 0;
	int m_iSecondTexture = 0;
	int m_iObjectColor = 0;
	CWindow* m_pWindow = nullptr;
	CShader* m_pShader = nullptr;
	CMesh* m_pMesh = nullptr;
	CTexture* m_pTexture = nullptr;
	CTransform* m_pTransform = nullptr;
	CCamera* m_pCamera = nullptr;
	CShader* m_pLightShader = nullptr;
	CMesh* m_pLightCube = nullptr;
	CSkyBox* m_pSkybox = nullptr;
	CShader* m_pSkyBoxShader = nullptr;
	glm::vec3 m_lightPos = glm::vec3(1.2f, 1.0f, 2.0f);
	unsigned int m_iCubemapTexture;

	static void MouseCallback(GLFWwindow* window, double xpos, double ypos);
	static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);
};

#endif // !VIEWPORT_H

#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "Viewport.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "Transform.h"
#include "Camera.h"
#include "SkyBox.h"
#include "Light.h"
#include <cstdint>

#pragma once
class CEngine
{
public:
	int32_t Initialize(void);
	int32_t Run(void);
	int32_t Finalize(void);
	CCamera* GetCamera() const { return m_pCamera; }

private:
	bool m_bIsRunning = false;
	int32_t m_iCheck = 0;
	int32_t m_iScreenWidth = 0;
	int32_t	m_iScreenHeight = 0;
	double m_fCurrentFrame = 0;
	float m_fDeltaTime = 0;
	double m_fLastFrame = 0;
	int32_t m_iFirstTexture = 0;
	int32_t m_iSecondTexture = 0;
	int32_t m_iObjectColor = 0;
	CViewport* m_pViewport = nullptr;
	CShader* m_pShader = nullptr;
	CMesh* m_pMesh = nullptr;
	CTexture* m_pTexture = nullptr;
	CTransform* m_pTransform = nullptr;
	CCamera* m_pCamera = nullptr;
	CSkyBox* m_pSkybox = nullptr;
	CShader* m_pSkyBoxShader = nullptr;
	CLight* m_pLight = nullptr;
	uint32_t m_iSkyboxTexture = 0;

	static void MouseCallback(GLFWwindow* a_window, double a_xposition, double a_yposition);
	static void FramebufferSizeCallback(GLFWwindow* a_window, int32_t a_width, int32_t a_height);
};

#endif // !VIEWPORT_H

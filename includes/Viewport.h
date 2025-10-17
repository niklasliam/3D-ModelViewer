#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "Window.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "Transform.h"
#include "Camera.h"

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

	static void MouseCallback(GLFWwindow* window, double xpos, double ypos);
	static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);
};

#endif // !VIEWPORT_H

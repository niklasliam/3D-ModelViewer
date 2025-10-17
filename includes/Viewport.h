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
	CCamera camera;
private:
	bool m_bIsRunning = false;
	int m_iCheck = 0;
	float lastFrame = 0.0f;
	CWindow* m_pWindow = nullptr;
	CShader* m_pShader = nullptr;
	CMesh* m_pMesh = nullptr;
	CTexture* m_pTexture = nullptr;
	CTransform* m_pTransform = nullptr;
};

#endif // !VIEWPORT_H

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

private:
	bool m_bIsRunning = false;
	int m_iCheck = 0;
	float lastFrame = 0.0f;
	CWindow window;
	CShader shader;
	CMesh mesh;
	CTexture texture;
	CTransform transform;
	CCamera camera;
};

#endif // !VIEWPORT_H

#ifndef VIEWPORT_H
#define VIEWPORT_H

#include "Window.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "Transform.h"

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
	CWindow window;
	CShader shader;
	CMesh mesh;
	CTexture texture;
	CTransform transform;
};

#endif // !VIEWPORT_H

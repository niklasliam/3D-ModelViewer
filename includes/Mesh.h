#ifndef MESH_H
#define MESH_H

#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#pragma once
class CMesh
{
public:
	void Initialize(void);
	void Run(void);
	void CreateLightCube(void);
	void RunLightCube(void);
	void Finalize(void);

private:
	std::vector<float> m_fVertices;
	std::vector<float> m_fLightVertices;
	std::vector<unsigned int> m_iIndices;
	unsigned int m_iVAO, m_iVBO;
	unsigned int m_iLightVAO, m_iLightVBO;
};


#endif // !MESH_H
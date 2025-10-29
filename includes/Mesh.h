#ifndef MESH_H
#define MESH_H

#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdint>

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
	std::vector<uint32_t> m_iIndices;
	std::vector<uint32_t> m_iLightIndices;
	uint32_t m_iVAO = 0;
	uint32_t m_iVBO = 0;
	uint32_t m_iEBO = 0;
	uint32_t m_iLightVAO = 0;
	uint32_t m_iLightVBO = 0;
	uint32_t m_iLightEBO = 0;
};


#endif // !MESH_H
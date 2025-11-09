#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdint>
#include <iostream>
#include <string>

#pragma once
class CShader
{
public:
	int32_t Initialize(void);
	void Run(void);
	bool LoadFromFiles(const std::string& a_vertexPath, const std::string& a_fragmentPath);
	void Finalize(void);
	unsigned int GetProgramID() const;

private:
	int32_t m_iFragmentShader = 0;
	int32_t m_iVertexShader = 0;
	int32_t m_iShaderProgram = 0;
	int32_t m_iSuccess = 0;
	char m_cInfoLog[512] = { 0 };
	std::string LoadFile(const std::string& a_path);
};


#endif // !SHADER_H
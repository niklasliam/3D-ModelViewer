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
	void Initialize(void);
	void Run(void);
	bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
	void Finalize(void);
	unsigned int GetProgramID() const;

private:
	const char* m_cVertexShaderSource = "#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"void main()\n"
		"{\n"
		"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
		"}\0";
	/*const char* m_cFragmentShaderSource = "#version 330 core\n"
		"out vec4 FragColor;\n"
		"void main()\n"
		"{\n"
		"   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
		"}\n\0";*/
	unsigned int m_iFragmentShader = 0;
	unsigned int m_iVertexShader = 0;
	unsigned int m_iShaderProgram = 0;
	int32_t m_iSuccess = 0;
	char m_cInfoLog[512];
	std::string LoadFile(const std::string& path);
};


#endif // !SHADER_H
#include "../Shader.h"
#include <fstream>
#include <sstream>
#include "../ErrorHandler.h"

/// <summary>
///  Create and link the shader program,
///  using the fragment and vertex shader.
/// </summary>
int32_t CShader::Initialize(void)
{
	//Create shader program object
	m_iShaderProgram = glCreateProgram();

	//Attach the compiled shaders to the program
	glAttachShader(m_iShaderProgram, m_iVertexShader);
	glAttachShader(m_iShaderProgram, m_iFragmentShader);

	//Link the shader program
	glLinkProgram(m_iShaderProgram);

	//Check if linking was successfull and if it wasn't, give error
	glGetProgramiv(m_iShaderProgram, GL_LINK_STATUS, &m_iSuccess);
	if (!m_iSuccess)
	{
		glGetProgramInfoLog(m_iShaderProgram, M_I_INFO_LOG_VALUE, nullptr, m_cInfoLog);
		CErrorHandler::ErrorMessage(M_I_MESSAGE_TEN, M_S_LNKSHDR_CMD);
		std::cerr << m_cInfoLog << std::endl; return M_I_ERROR_TEN;
	}
	return M_I_VALUE_ZERO;
}

/// <summary>
/// Activate the shader program, to use it for rendering.
/// </summary>
void CShader::Activate(void) const
{
	glUseProgram(m_iShaderProgram);
}

/// <summary>
/// To be able to load the Text file
/// </summary>
/// <param name="path">Take the file path</param>
/// <returns>The contains of the file as string</returns>
std::string CShader::LoadFile(const std::string& a_path)
{
	//Try to access file through path
	std::ifstream file(a_path); if (!file) std::cerr << "Cannot read " << a_path << std::endl;
	//Create a stringstream buffer
	std::stringstream buffer;
	//Read all of the content
	buffer << file.rdbuf();
	//Transform all of the content into string and return 
	return buffer.str();
}

/// <summary>
///  Load, compile and validate the fragment and vertex shader.
/// </summary>
/// <param name="vertexPath">Path of the vertex shader file</param>
/// <param name="fragmentPath">Path of the fragment shader file</param>
/// <returns></returns>
bool CShader::LoadFromFiles(const std::string& a_vertexPath, const std::string& a_fragmentPath)
{
	//Load fragment and vertex files and convert them to conts chars* for OpenGL
	std::string vertexCode = LoadFile(a_vertexPath);
	std::string fragmentCode = LoadFile(a_fragmentPath);

	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();

	//Create vertex shader
	m_iVertexShader = glCreateShader(GL_VERTEX_SHADER);

	//Load code into shader
	glShaderSource(m_iVertexShader, M_I_VALUE_ONE, &vShaderCode, nullptr);

	//Compile on GPU
	glCompileShader(m_iVertexShader);

	//Check if shader was compiled successfully
	glGetShaderiv(m_iVertexShader, GL_COMPILE_STATUS, &m_iSuccess);
	if (!m_iSuccess) {
		glGetShaderInfoLog(m_iVertexShader, M_I_INFO_LOG_VALUE, nullptr, m_cInfoLog);
		CErrorHandler::ErrorMessage(M_I_MESSAGE_SEVEN, M_S_VRTSHDR_CMD);
		std::cerr << a_vertexPath << ": " << m_cInfoLog << std::endl; return false;
	}

	//Create fragment shader
	m_iFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	//Load code into shader
	glShaderSource(m_iFragmentShader, M_I_VALUE_ONE, &fShaderCode, nullptr);

	//Compile on GPU
	glCompileShader(m_iFragmentShader);

	//Check if shader was compiled successfully
	glGetShaderiv(m_iFragmentShader, GL_COMPILE_STATUS, &m_iSuccess);
	if (!m_iSuccess) {
		glGetShaderInfoLog(m_iFragmentShader, M_I_INFO_LOG_VALUE, nullptr, m_cInfoLog);
		CErrorHandler::ErrorMessage(M_I_MESSAGE_EIGHT, M_S_FRGSHDR_CMD);
		std::cerr << a_fragmentPath << ": " << m_cInfoLog << std::endl; return false;
	}

	return true;
}

/// <summary>
/// Delete the created shader objects and shader program
/// </summary>
void CShader::Finalize(void)
{

	glDeleteShader(m_iVertexShader);
	glDeleteShader(m_iFragmentShader);
	glDeleteProgram(m_iShaderProgram);
}

/// <summary>
/// Return ID of the shader program.
/// </summary>
/// <returns>Shader shader program ID</returns>
unsigned int CShader::GetProgramID() const
{
	return m_iShaderProgram;
}

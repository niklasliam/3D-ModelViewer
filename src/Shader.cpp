#include "../Shader.h"
#include <fstream>
#include <sstream>

void CShader::Initialize(void)
{
    //Vertex Shader
    m_iVertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_iVertexShader, 1, &m_cVertexShaderSource, nullptr);
    glCompileShader(m_iVertexShader);

    glGetShaderiv(m_iVertexShader, GL_COMPILE_STATUS, &m_iSuccess);
    if (!m_iSuccess) {
        glGetShaderInfoLog(m_iVertexShader, 512, nullptr, m_cInfoLog);
        std::cerr << "ERROR: Compiling Vertex Shader failed:\n" << m_cInfoLog << std::endl;
    }

    //Fragment Shader
    /*m_iFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_iFragmentShader, 1, &m_cFragmentShaderSource, nullptr);
    glCompileShader(m_iFragmentShader);

    glGetShaderiv(m_iFragmentShader, GL_COMPILE_STATUS, &m_iSuccess);
    if (!m_iSuccess)
    {
        glGetShaderInfoLog(m_iFragmentShader, 512, nullptr, m_cInfoLog);
        std::cerr << "ERROR: Compiling Fragment Shader failed:\n" << m_cInfoLog << std::endl;
    }*/
}


void CShader::Run(void)
{
    m_iShaderProgram = glCreateProgram();
    glAttachShader(m_iShaderProgram, m_iVertexShader);
    glAttachShader(m_iShaderProgram, m_iFragmentShader);
    glLinkProgram(m_iShaderProgram);

    glGetProgramiv(m_iShaderProgram, GL_LINK_STATUS, &m_iSuccess);
    if (!m_iSuccess) {
        glGetProgramInfoLog(m_iShaderProgram, 512, nullptr, m_cInfoLog);
        std::cerr << "ERROR:Linking Shader failed:\n" << m_cInfoLog << std::endl;
    }
    glUseProgram(m_iShaderProgram);
    float timeValue = static_cast<float>(glfwGetTime());
    float greenValue = (sin(timeValue) / 2.0f) + 0.5f;
    int vertexColorLocation = glGetUniformLocation(m_iShaderProgram, "ourColor");
    glUniform4f(vertexColorLocation, 0.3f, greenValue, 0.2f, 1.0f); //Hell grün
}


std::string CShader::LoadFile(const std::string& path)
{
    std::ifstream file(path);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

    bool CShader::LoadFromFiles(const std::string & vertexPath, const std::string & fragmentPath)
    {
        std::string vertexCode = LoadFile(vertexPath);
        std::string fragmentCode = LoadFile(fragmentPath);

        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();

        // Vertex Shader
        m_iVertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(m_iVertexShader, 1, &vShaderCode, nullptr);
        glCompileShader(m_iVertexShader);

        glGetShaderiv(m_iVertexShader, GL_COMPILE_STATUS, &m_iSuccess);
        if (!m_iSuccess) {
            glGetShaderInfoLog(m_iVertexShader, 512, nullptr, m_cInfoLog);
            std::cerr << "ERROR: Vertex Shader Compile Failed:\n" << m_cInfoLog << std::endl;
            return false;
        }

        // Fragment Shader
        m_iFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(m_iFragmentShader, 1, &fShaderCode, nullptr);
        glCompileShader(m_iFragmentShader);

        glGetShaderiv(m_iFragmentShader, GL_COMPILE_STATUS, &m_iSuccess);
        if (!m_iSuccess) {
            glGetShaderInfoLog(m_iFragmentShader, 512, nullptr, m_cInfoLog);
            std::cerr << "ERROR: Fragment Shader Compile Failed:\n" << m_cInfoLog << std::endl;
            return false;
        }

        return true;
    }

void CShader::Finalize(void)
{
    glDeleteShader(m_iVertexShader);
    glDeleteShader(m_iFragmentShader);
    glDeleteProgram(m_iShaderProgram);
}

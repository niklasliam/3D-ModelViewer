#include "../Shader.h"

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
    m_iFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_iFragmentShader, 1, &m_cFragmentShaderSource, nullptr);
    glCompileShader(m_iFragmentShader);

    glGetShaderiv(m_iFragmentShader, GL_COMPILE_STATUS, &m_iSuccess);
    if (!m_iSuccess)
    {
        glGetShaderInfoLog(m_iFragmentShader, 512, nullptr, m_cInfoLog);
        std::cerr << "ERROR: Compiling Fragment Shader failed:\n" << m_cInfoLog << std::endl;
    }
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
}

void CShader::Finalize(void)
{
    glDeleteShader(m_iVertexShader);
    glDeleteShader(m_iFragmentShader);
    glDeleteProgram(m_iShaderProgram);
}

#include "../Light.h"

void CLight::Initialize()
{
    // Light Shader
    m_pLightShader = new CShader();
    m_pLightShader->LoadFromFiles("../shaders/light.vert", "../shaders/light.frag");
    m_pLightShader->Initialize();

    // Light Cube Mesh
    m_pLightCube = new CMesh();
    m_pLightCube->CreateLightCube();
}

void CLight::Run(CShader& mainShader, CCamera& camera, int screenWidth, int screenHeight)
{
    // ---- Main Shader Light Uniforms ----
    glUseProgram(mainShader.GetProgramID());

    glUniform3fv(glGetUniformLocation(mainShader.GetProgramID(), "lightPos"), 1, glm::value_ptr(m_LightPos));
    glUniform3fv(glGetUniformLocation(mainShader.GetProgramID(), "viewPos"), 1, glm::value_ptr(camera.GetPosition()));
    glUniform3f(glGetUniformLocation(mainShader.GetProgramID(), "lightColor"), 1.0f, 1.0f, 1.0f);

    glm::mat4 model = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(mainShader.GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(model));

    glm::mat4 view = camera.GetViewMatrix();
    glUniformMatrix4fv(glGetUniformLocation(mainShader.GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));

    glm::mat4 projection = glm::perspective(glm::radians(camera.GetFOV()),
        (float)screenWidth / screenHeight, 0.1f, 100.0f);
    glUniformMatrix4fv(glGetUniformLocation(mainShader.GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));


    // ---- Light Cube Rendering ----
    m_pLightShader->Run();
    m_pLightCube->RunLightCube();

    model = glm::mat4(1.0f);
    model = glm::translate(model, m_LightPos);
    model = glm::scale(model, glm::vec3(0.2f));

    view = camera.GetViewMatrix();
    projection = glm::perspective(glm::radians(camera.GetFOV()),
        (float)screenWidth / screenHeight, 0.1f, 100.0f);

    glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    m_pLightCube->Run();
}

void CLight::Finalize()
{
    if (m_pLightShader != nullptr)
    {
        delete m_pLightShader;
        m_pLightShader = nullptr;
    }

    if (m_pLightCube != nullptr)
    {
        delete m_pLightCube;
        m_pLightCube = nullptr;
    }
}
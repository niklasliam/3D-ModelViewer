#include "../Transform.h"

void CTransform::Initialize() 
{
    trans = glm::mat4(1.0f);

}

void CTransform::Run(const CShader& shader, const CCamera& camera)
{
    // MODEL
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f),
        glm::vec3(0.5f, 1.0f, 0.0f));

    // VIEW
    glm::mat4 view = camera.GetViewMatrix();

    // --- PROJECTION: dynamisch aus Fenstergröße ---
    GLFWwindow* win = camera.GetWindow(); // benötigt GetWindow() in CCamera
    int width = 800, height = 600;
    if (win)
        glfwGetFramebufferSize(win, &width, &height);

    if (height == 0) height = 1; // safety
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

    // MVP
    glm::mat4 mvp = projection * view * model;

    // An Shader schicken
    unsigned int mvpLoc = glGetUniformLocation(shader.GetProgramID(), "transform");
    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mvp));

}

void CTransform::Finalize()
{

}
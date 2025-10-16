#include "../Transform.h"

void CTransform::Initialize() 
{
    trans = glm::mat4(1.0f);

}

void CTransform::Run(const CShader& shader)
{
    // MODEL: dein Objekt selbst (Rotation, Skalierung, Position)
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

    // VIEW: Kamera leicht zurücksetzen, damit man das Objekt sieht
    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));

    // PROJECTION: Perspektivische Projektion
    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
        1700.0f / 900.0f, // Fensterverhältnis
        0.1f, 100.0f);

    // Endgültige Matrix
    glm::mat4 mvp = projection * view * model;

    // An Shader schicken
    unsigned int mvpLoc = glGetUniformLocation(shader.GetProgramID(), "transform");
    glUniformMatrix4fv(mvpLoc, 1, GL_FALSE, glm::value_ptr(mvp));

}

void CTransform::Finalize()
{

}
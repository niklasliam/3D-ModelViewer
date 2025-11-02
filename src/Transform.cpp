#include "../Transform.h"

/// <summary>
/// Set the transformation matrix to a matrix unit
/// (No scaling, rotation or shifting).
/// </summary>
void CTransform::Initialize() 
{
    m_trans = glm::mat4(1.0f);
}

/// <summary>
/// This method is called upon every frame, it calculates 
/// the model-, view- and projection matrix for the shader.
/// </summary>
/// <param name="shader">The shader of the game object</param>
/// <param name="camera">The camera that is controlled by the user</param>
void CTransform::Run(const CShader& a_shader, const CCamera& a_camera)
{
    m_model = glm::mat4(1.0f);
    //Roatate the object over time
    m_model = glm::rotate(m_model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

    //View matrix is calculated by camera
    m_view = a_camera.GetViewMatrix();

    //Set window size for aspect ratio
    GLFWwindow* win = a_camera.GetWindow();
    m_iWidth = 800; 
    m_iHeight = 600;
    //Get current size
    if (win) glfwGetFramebufferSize(win, &m_iWidth, &m_iHeight);
    //No division by 0
    if (m_iHeight == 0) m_iHeight = 1;
    //Calculate aspect ratio
    m_fAspect = static_cast<float>(m_iWidth) / static_cast<float>(m_iHeight);
    //Perspective projection
    m_projection = glm::perspective(glm::radians(45.0f), m_fAspect, 0.1f, 100.0f);

    //Send these three matrixes to shader
    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(m_model));
    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(m_view));
    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(m_projection));

}

void CTransform::Finalize()
{

}
#include "../Transform.h"

/// <summary>
/// Set the transformation matrix to a matrix unit
/// (No scaling, rotation or shifting).
/// </summary>
void CTransform::Initialize() 
{
    m_trans = glm::mat4(M_I_FLOAT_VALUE_ONE);
}

/// <summary>
/// This method is called upon every frame, it calculates 
/// the model-, view- and projection matrix for the shader.
/// </summary>
/// <param name="shader">The shader of the game object</param>
/// <param name="camera">The camera that is controlled by the user</param>
void CTransform::Calculate(const CShader& a_shader, const CCamera& a_camera)
{
    m_model = glm::mat4(M_I_FLOAT_VALUE_ONE);
    //Roatate the object over time
    m_model = glm::rotate(m_model, (float)glfwGetTime() * glm::radians(M_I_FLOAT_VALUE_FIFTY), 
    glm::vec3(M_I_FLOAT_VALUE_ZERO_FIVE, M_I_FLOAT_VALUE_ONE, M_I_FLOAT_VALUE_ZERO));

    //View matrix is calculated by camera
    m_view = a_camera.GetViewMatrix();

    //Set window size for aspect ratio
    GLFWwindow* win = a_camera.GetWindow();
    m_iWidth = M_I_VALUE_EIGHTHUNDRED;
    m_iHeight = M_I_VALUE_SIXHUNDRED;
    //Get current size
    if (win) glfwGetFramebufferSize(win, &m_iWidth, &m_iHeight);
    //No division by 0
    if (m_iHeight == M_I_VALUE_ZERO) m_iHeight = M_I_VALUE_ONE;
    //Calculate aspect ratio
    m_fAspect = static_cast<float>(m_iWidth) / static_cast<float>(m_iHeight);
    //Perspective projection
    m_projection = glm::perspective(glm::radians(M_I_FLOAT_VALUE_FOUR_FIVE), m_fAspect,
    M_I_FLOAT_VALUE_ZERO_ONE, M_I_FLOAT_VALUE_HUNDRED);

    //Send these three matrixes to shader
    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), M_S_MODEL_CMD), M_I_VALUE_ONE,
    GL_FALSE, glm::value_ptr(m_model));

    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), M_S_VIEW_CMD), M_I_VALUE_ONE, 
    GL_FALSE, glm::value_ptr(m_view));

    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), M_S_PROJCT_CMD), M_I_VALUE_ONE, 
    GL_FALSE, glm::value_ptr(m_projection));

}
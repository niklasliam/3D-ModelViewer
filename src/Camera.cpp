#include "../Camera.h"

void CCamera::Initialize(GLFWwindow* window)
{
    m_window = window;
}


void CCamera::Run(float deltaTime)
{
    float velocity = m_speed * deltaTime;

    // Bewegung entlang Front-Vektor
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
        m_cameraPos += m_cameraFront * velocity;
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
        m_cameraPos -= m_cameraFront * velocity;

    // Seitwärtsbewegung (Rechts-/Linksschritt)
    glm::vec3 right = glm::normalize(glm::cross(m_cameraFront, m_cameraUp));
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
        m_cameraPos -= right * velocity;
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
        m_cameraPos += right * velocity;

    // View-Matrix berechnen
    m_view = glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
}
glm::mat4 CCamera::GetViewMatrix() const
{
	return m_view;
}

void CCamera::Finalize()
{

}
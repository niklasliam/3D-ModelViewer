#include "../Camera.h"

void CCamera::Initialize(GLFWwindow* window)
{
    m_window = window;
}


void CCamera::Run(float deltaTime)
{
    m_fVelocity = m_fSpeed * deltaTime;

    // Bewegung entlang Front-Vektor
    if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS)
        m_cameraPos += m_cameraFront * m_fVelocity;
    if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS)
        m_cameraPos -= m_cameraFront * m_fVelocity;

    // Seitwärtsbewegung (Rechts-/Linksschritt)
    glm::vec3 right = glm::normalize(glm::cross(m_cameraFront, m_cameraUp));
    if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS)
        m_cameraPos -= right * m_fVelocity;
    if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS)
        m_cameraPos += right * m_fVelocity;

    // View-Matrix berechnen
    m_view = glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
}

glm::mat4 CCamera::GetViewMatrix() const
{
	return m_view;
}

void CCamera::ProcessMouseMovement(float xpos, float ypos)
{
    if (m_bFirstMouse)
    {
        m_fLastX = xpos;
        m_fLastY = ypos;
        m_bFirstMouse = false;
    }

    m_fXoffset = xpos - m_fLastX;
    m_fYoffset = m_fLastY - ypos; // y-Koordinate invertiert
    m_fLastX = xpos;
    m_fLastY = ypos;

    m_fXoffset *= m_fSensitivity;
    m_fYoffset *= m_fSensitivity;

    m_fYaw += m_fXoffset;
    m_fPitch += m_fYoffset;

    // Pitch begrenzen
    if (m_fPitch > 89.0f) m_fPitch = 89.0f;
    if (m_fPitch < -89.0f) m_fPitch = -89.0f;

    // Front-Vektor neu berechnen
    glm::vec3 front;
    front.x = cos(glm::radians(m_fYaw)) * cos(glm::radians(m_fPitch));
    front.y = sin(glm::radians(m_fPitch));
    front.z = sin(glm::radians(m_fYaw)) * cos(glm::radians(m_fPitch));
    m_cameraFront = glm::normalize(front);
}


void CCamera::Finalize()
{

}
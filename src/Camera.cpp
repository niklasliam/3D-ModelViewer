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

void CCamera::ProcessMouseMovement(float xpos, float ypos)
{
    if (m_firstMouse)
    {
        m_lastX = xpos;
        m_lastY = ypos;
        m_firstMouse = false;
    }

    float xoffset = xpos - m_lastX;
    float yoffset = m_lastY - ypos; // y-Koordinate invertiert
    m_lastX = xpos;
    m_lastY = ypos;

    xoffset *= m_sensitivity;
    yoffset *= m_sensitivity;

    m_yaw += xoffset;
    m_pitch += yoffset;

    // Pitch begrenzen
    if (m_pitch > 89.0f) m_pitch = 89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;

    // Front-Vektor neu berechnen
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_cameraFront = glm::normalize(front);
}


void CCamera::Finalize()
{

}
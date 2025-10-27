#include "../Camera.h"

/// <summary>
/// Save the window pointer in the camera, to catch input later. 
/// </summary>
/// <param name="window">The application window</param>
void CCamera::Initialize(GLFWwindow* window)
{
    m_pWindow = window;
}

/// <summary>
/// Is responsible for the camera movement.
/// </summary>
/// <param name="deltaTime">Time in seconds since last frame</param>
void CCamera::Run(float deltaTime)
{
    //Make velocity independant from frame rate
    m_fVelocity = m_fSpeed * deltaTime;

    //When pressin W move forward and by pressing S move backwards
    if (glfwGetKey(m_pWindow, GLFW_KEY_W) == GLFW_PRESS) m_cameraPos += m_cameraFront * m_fVelocity;
    if (glfwGetKey(m_pWindow, GLFW_KEY_S) == GLFW_PRESS) m_cameraPos -= m_cameraFront * m_fVelocity;

    //When pressin A move leftwards and by pressing S move rightwards (right vector required)
    glm::vec3 right = glm::normalize(glm::cross(m_cameraFront, m_cameraUp));
    if (glfwGetKey(m_pWindow, GLFW_KEY_A) == GLFW_PRESS) m_cameraPos -= right * m_fVelocity;
    if (glfwGetKey(m_pWindow, GLFW_KEY_D) == GLFW_PRESS) m_cameraPos += right * m_fVelocity;

    //Calculate the view matrix 
    m_view = glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
}

/// <summary>
/// Return the calculated view matrix.
/// </summary>
glm::mat4 CCamera::GetViewMatrix() const
{
	return m_view;
}

/// <summary>
/// Process the given mouse movement, to process mouse rotation.
/// </summary>
/// <param name="xpos">Current mouse x-position</param>
/// <param name="ypos">Current mouse y-position</param>
void CCamera::ProcessMouseMovement(float xpos, float ypos)
{
    //First mouse input saves the current position as last position, to deny big jumps
    if (m_bFirstMouse)
    {
        m_fLastX = xpos;
        m_fLastY = ypos;
        m_bFirstMouse = false;
    }

    //Calculate the difference between the current and last mouse position
    m_fXoffset = xpos - m_fLastX;
    //Inverted
    m_fYoffset = m_fLastY - ypos; 

    //Update last known mouse position for next frame  
    m_fLastX = xpos;
    m_fLastY = ypos;

    //Apply sensitivity 
    m_fXoffset *= m_fSensitivity;
    m_fYoffset *= m_fSensitivity;

    //Increase the rotation of the y-axis with the x-offset 
    m_fYaw += m_fXoffset;
    //Increase the rotation of the x-axis with the y-offset 
    m_fPitch += m_fYoffset;

    //Lock pitch so camera cant loop over or under its own "head"
    if (m_fPitch > 89.0f) m_fPitch = 89.0f;
    if (m_fPitch < -89.0f) m_fPitch = -89.0f;

    //Calculate the new front vector
    glm::vec3 front;
    //X = cos(yaw) * cos(pitch)
    front.x = cos(glm::radians(m_fYaw)) * cos(glm::radians(m_fPitch));
    //Y = sin(pitch)
    front.y = sin(glm::radians(m_fPitch));
    //Z = sin(yaw) * cos(pitch)
    front.z = sin(glm::radians(m_fYaw)) * cos(glm::radians(m_fPitch));
    //Normalise the vector, so its length is 1, for constant movement velocity in look direction
    m_cameraFront = glm::normalize(front);
}

void CCamera::Finalize()
{

}
#include "../Camera.h"

/// <summary>
/// Save the window pointer in the camera, to catch input later. 
/// Also initialize the data for the variables that are used later on.
/// </summary>
/// <param name="window">The application window</param>
void CCamera::Initialize(GLFWwindow* a_window)
{
    m_pWindow = a_window;

    m_cameraPos = glm::vec3(M_F_ZERO_POSITION_X, M_F_ZERO_POSITION_Y, M_F_THREE_POSITION_Z);
    m_cameraFront = glm::vec3(M_F_ZERO_POSITION_X, M_F_ZERO_POSITION_Y, M_F_NEGATIVE_ONE_POSITION_Z);
    m_cameraUp = glm::vec3(M_F_ZERO_POSITION_X, M_F_ONE_POSITION_Y, M_F_ZERO_POSITION_Y);
    m_fSpeed = M_F_DEFAULT_SPEED_VALUE;
    m_fYaw = M_F_DEFAULT_YAW_VALUE;
    m_fLastX = M_F_DEFAULT_LAST_X;
    m_fLastY = M_F_DEFAULTLASTY;
    m_fSensitivity = M_F_DEFAULT_SENSITIVITY;
    m_fFOV = M_F_DEFAULT_FOV;
}

/// <summary>
/// Is responsible for the camera movement.
/// </summary>
/// <param name="deltaTime">Time in seconds since last frame</param>
void CCamera::MoveCamera(float a_deltaTime)
{
    //Make velocity independant from frame rate
    m_fVelocity = m_fSpeed * a_deltaTime;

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
void CCamera::ProcessMouseMovement(float a_xposition, float a_yposition)
{
    //First mouse input saves the current position as last position, to deny big jumps
    if (m_bFirstMouse)
    {
        m_fLastX = a_xposition;
        m_fLastY = a_yposition;
        m_bFirstMouse = false;
    }

    //Calculate the difference between the current and last mouse position
    m_fXoffset = a_xposition - m_fLastX;
    //Inverted
    m_fYoffset = m_fLastY - a_yposition; 

    //Update last known mouse position for next frame  
    m_fLastX = a_xposition;
    m_fLastY = a_yposition;

    //Apply sensitivity 
    m_fXoffset *= m_fSensitivity;
    m_fYoffset *= m_fSensitivity;

    //Increase the rotation of the y-axis with the x-offset 
    m_fYaw += m_fXoffset;
    //Increase the rotation of the x-axis with the y-offset 
    m_fPitch += m_fYoffset;

    //Lock pitch so camera cant loop over or under its own "head"
    if (m_fPitch > M_F_POSITIVE_PITCH) m_fPitch = M_F_POSITIVE_PITCH;
    if (m_fPitch < M_F_NEGATIVE_PITCH) m_fPitch = M_F_NEGATIVE_PITCH;

    //Calculate the new front vector
    //X = cos(yaw) * cos(pitch)
    m_front.x = cos(glm::radians(m_fYaw)) * cos(glm::radians(m_fPitch));
    //Y = sin(pitch)
    m_front.y = sin(glm::radians(m_fPitch));
    //Z = sin(yaw) * cos(pitch)
    m_front.z = sin(glm::radians(m_fYaw)) * cos(glm::radians(m_fPitch));
    //Normalise the vector, so its length is 1, for constant movement velocity in look direction
    m_cameraFront = glm::normalize(m_front);
}


#include "../SkyBox.h"

/// <summary>
/// Create skybox vertex data and configure VAO and VBO.
/// </summary>
void CSkyBox::Initialize()
{
    //Create VAO
    glGenVertexArrays(M_I_VALUE_ONE, &m_iVAO);
    //Create VBO
    glGenBuffers(M_I_VALUE_ONE, &m_iVBO);
    glGenBuffers(M_I_VALUE_ONE, &m_iEBO);

    //Bind VAO
    glBindVertexArray(m_iVAO);
    //Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, m_iVBO);
    //Load vertex data, from RAM to GPU
    glBufferData(GL_ARRAY_BUFFER, m_fSkyboxVertices.size() * sizeof(float), m_fSkyboxVertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_iEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_iSkyboxIndices.size() * sizeof(uint32_t), m_iSkyboxIndices.data(), GL_STATIC_DRAW);
    
    glEnableVertexAttribArray(M_I_VALUE_ZERO);
    glVertexAttribPointer(M_I_VALUE_ZERO, M_I_VALUE_THREE, GL_FLOAT, GL_FALSE, M_I_VALUE_THREE * sizeof(float), (void*)M_I_VALUE_ZERO);
    //Unbind
    glBindVertexArray(M_I_VALUE_ZERO);
}

/// <summary>
/// Render skybox behind the scene.
/// </summary>
/// <param name="shader">Reference to skybox shader</param>
/// <param name="camera">Referencet to camera for view matrix and FOV</param>
/// <param name="cubemapTexture">Texture for the cubemap</param>
/// <param name="screenWidth">Width data that is used for the screen</param>
/// <param name="screenHeight">Height data that is used for the screen</param>
void CSkyBox::Render(CShader& a_shader, const CCamera& a_camera, GLuint a_cubemapTexture, int32_t a_screenWidth, int32_t a_screenHeight)
{
    //Deactivate the skybox being able to change depth
    glDepthMask(GL_FALSE); 
    //Deny errors in sky
    glDepthFunc(GL_LEQUAL);

    //Actiavte the skybox shader
    a_shader.Activate();

    //Create view without translation, so ths skybox is always around the camera
    glm::mat4 view = glm::mat4(glm::mat3(a_camera.GetViewMatrix()));
    //Create perspective projection based on camera FOV and window data
    glm::mat4 projection = glm::perspective(glm::radians(a_camera.GetFieldOfView()), (float)a_screenWidth / 
                                           (float)a_screenHeight, M_I_VALUE_ZERO_ONE, M_I_VALUE_HUNDRED);

    //Pass on matrixes to shader
    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), M_S_VIEW_CMD), M_I_VALUE_ONE, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(a_shader.GetProgramID(), M_S_PROJCT_CMD), M_I_VALUE_ONE, GL_FALSE, glm::value_ptr(projection));

    //Bind cube map texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, a_cubemapTexture);
    glUniform1i(glGetUniformLocation(a_shader.GetProgramID(), M_S_SKYBOX_CMD), M_I_VALUE_ZERO);

    //Draw
    glBindVertexArray(m_iVAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_iSkyboxIndices.size()), GL_UNSIGNED_INT, DRAW_OFFSET_ZERO);
    glBindVertexArray(M_I_VALUE_ZERO);

    //Reset depth state to "normal" again
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
}

/// <summary>
/// Delete all GPU objects.
/// </summary>
void CSkyBox::Finalize()
{
    glDeleteVertexArrays(M_I_VALUE_ONE, &m_iVAO);
    glDeleteBuffers(M_I_VALUE_ONE, &m_iVBO);
}
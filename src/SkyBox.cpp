#include "../SkyBox.h"

/// <summary>
/// Create skybox vertex data and configure VAO and VBO.
/// </summary>
void CSkyBox::Initialize()
{
    m_fSkyboxVertices = {
        //Positions (6 sides)
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
    
    //Create VAO
    glGenVertexArrays(1, &m_iVAO);
    //Create VBO
    glGenBuffers(1, &m_iVBO);
    //Bind VAO
    glBindVertexArray(m_iVAO);
    //Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, m_iVBO);
    //Load vertex data, from RAM to GPU
    glBufferData(GL_ARRAY_BUFFER, m_fSkyboxVertices.size() * sizeof(float), m_fSkyboxVertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    //Unbind
    glBindVertexArray(0);
}

/// <summary>
/// Render skybox behind the scene.
/// </summary>
/// <param name="shader">Reference to skybox shader</param>
/// <param name="camera">Referencet to camera for view matrix and FOV</param>
/// <param name="cubemapTexture">Texture for the cubemap</param>
/// <param name="screenWidth">Width data that is used for the screen</param>
/// <param name="screenHeight">Height data that is used for the screen</param>
void CSkyBox::Run(CShader& shader, const CCamera& camera, GLuint cubemapTexture, int32_t screenWidth, int32_t screenHeight)
{
    //Deactivate the skybox being able to change depth
    glDepthMask(GL_FALSE); 
    //Deny errors in sky
    glDepthFunc(GL_LEQUAL);

    //Actiavte the skybox shader
    shader.Run();

    //Create view without translation, so ths skybox is always around the camera
    glm::mat4 view = glm::mat4(glm::mat3(camera.GetViewMatrix()));
    //Create perspective projection based on camera FOV and window data
    glm::mat4 projection = glm::perspective(glm::radians(camera.GetFOV()), (float)screenWidth / 
                                           (float)screenHeight, 0.1f, 100.0f);

    //Pass on matrixes to shader
    glUniformMatrix4fv(glGetUniformLocation(shader.GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shader.GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    //Bind cube map texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
    glUniform1i(glGetUniformLocation(shader.GetProgramID(), "skybox"), 0);

    //Draw
    glBindVertexArray(m_iVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);

    //Reset depth state to "normal" again
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
}

/// <summary>
/// Delete all GPU objects.
/// </summary>
void CSkyBox::Finalize()
{
    glDeleteVertexArrays(1, &m_iVAO);
    glDeleteBuffers(1, &m_iVBO);
}
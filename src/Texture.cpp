#include "../Texture.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"
#include<iostream>
#include<string>
#include <vector>
#include"../ErrorHandler.h"

/// <summary>
/// Configure and create two 2D textures, 
/// that will be used for the main object.
/// </summary>
int32_t CTexture::Initialize(void) 
{
    //Create the new textures and bind them as active
    glGenTextures(M_I_VALUE_ONE, &m_iFirstTexture);
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);
    //Wrapping and filtering configurations 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glGenTextures(M_I_VALUE_ONE, &m_iSecondTexture);
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //Load the image file (and rotate correctly)
    stbi_set_flip_vertically_on_load(true);
    m_cFirstTextureData = stbi_load(M_S_CONTXT_CMD, &m_iWidth, &m_iHeight, &m_iChannels, M_I_VALUE_ZERO);
    m_cSecondTextureData = stbi_load(M_S_AWETXT_CMD, &m_iWidth, &m_iHeight, &m_iChannels, M_I_VALUE_ZERO);

    //Bind the first texture
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);
    if (m_cFirstTextureData)
    {
        glTexImage2D(GL_TEXTURE_2D, M_I_VALUE_ZERO, GL_RGB, m_iWidth, m_iHeight, 
        M_I_VALUE_ZERO, GL_RGB, GL_UNSIGNED_BYTE, m_cFirstTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_EIGHTTEEN, M_S_FRSTTXT_CMD);
        return M_I_ERROR_EIGHTTEEN;
    }

    //Bind the second texture
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
    if (m_cSecondTextureData)
    {
        GLenum format;
        if (m_iChannels == M_I_VALUE_FOUR) format = GL_RGBA;
        else format = GL_RGB;

        glTexImage2D(GL_TEXTURE_2D, M_I_VALUE_ZERO, format, m_iWidth, m_iHeight, 
        M_I_VALUE_ZERO, format, GL_UNSIGNED_BYTE, m_cSecondTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_NINETEEN, M_S_SCNDTXT_CMD);
        return M_I_ERROR_NINETEEN;
    }

    //Clean up the image data
    stbi_image_free(m_cFirstTextureData);
    stbi_image_free(m_cSecondTextureData);
    return M_I_VALUE_ZERO;
}

/// <summary>
/// Activate both of the textures and bind them,
/// for the shader to use them later on.
/// </summary>
void CTexture::ActivateTextures(void)
{
    //Activate first texture and bind it
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);

    //Activate second texture and bind it
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
}

/// <summary>
/// Loads the 6 image files that are used for the skybox.
/// </summary>
/// <returns>The created cubemap texture ID</returns>
int32_t CTexture::LoadSkybox(void)
{
    //Create cumbe map texture object
    glGenTextures(M_I_VALUE_ONE, &m_iSkyboxTexture);
    //Bind the cubmap
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_iSkyboxTexture);

    //Load the image and save it for every side of the cubmap
    for (unsigned int i = M_I_VALUE_ZERO; i < m_faces.size(); i++)
    {
        m_cSkyboxTextureData = stbi_load(m_faces[i].c_str(), &m_iWidth, &m_iHeight, &m_iChannels, M_I_VALUE_ZERO);
        if (m_cSkyboxTextureData)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, M_I_VALUE_ZERO, GL_RGB, 
            m_iWidth, m_iHeight, M_I_VALUE_ZERO, GL_RGB, GL_UNSIGNED_BYTE, m_cSkyboxTextureData);
            stbi_image_free(m_cSkyboxTextureData);
        }
        else
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_SIXTEEN, M_S_INISKBX_CMD);
            stbi_image_free(m_cSkyboxTextureData);
            return M_I_ERROR_SIXTEEN;
        }
    }
    //Set filter and maping for cube map
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return m_iSkyboxTexture;
}

/// <summary>
/// Clean up, by deleting all of the textures.
/// </summary>
void CTexture::Finalize(void)
{
    glDeleteTextures(M_I_VALUE_ONE, &m_iFirstTexture);
    glDeleteTextures(M_I_VALUE_ONE, &m_iSecondTexture);
    glDeleteTextures(M_I_VALUE_ONE, &m_iSkyboxTexture);
}
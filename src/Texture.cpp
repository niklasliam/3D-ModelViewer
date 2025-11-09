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
    glGenTextures(1, &m_iFirstTexture);
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);
    //Wrapping and filtering configurations 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glGenTextures(1, &m_iSecondTexture);
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //Load the image file (and rotate correctly)
    stbi_set_flip_vertically_on_load(true);
    m_cFirstTextureData = stbi_load("../textures/container.jpg", &m_iWidth, &m_iHeight, &m_iChannels, 0);
    m_cSecondTextureData = stbi_load("../textures/awesomeface.png", &m_iWidth, &m_iHeight, &m_iChannels, 0);

    //Bind the first texture
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);
    if (m_cFirstTextureData)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_iWidth, m_iHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, m_cFirstTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        CErrorHandler::ErrorMessage(18, "Couldn't load first texture!");
        return -18;
    }

    //Bind the second texture
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
    if (m_cSecondTextureData)
    {
        GLenum format;
        if (m_iChannels == 4) format = GL_RGBA;
        else format = GL_RGB;

        glTexImage2D(GL_TEXTURE_2D, 0, format, m_iWidth, m_iHeight, 0, format, GL_UNSIGNED_BYTE, m_cSecondTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        CErrorHandler::ErrorMessage(19, "Couldn't load the second texture!");
        return -19;
    }

    //Clean up the image data
    stbi_image_free(m_cFirstTextureData);
    stbi_image_free(m_cSecondTextureData);
    return 0;
}

/// <summary>
/// Activate both of the textures and bind them,
/// for the shader to use them later on.
/// </summary>
void CTexture::Run(void)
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
    //A list with the 6 texture files in order
    m_faces = 
    {
        "../textures/skybox/right.jpg",
        "../textures/skybox/left.jpg",
        "../textures/skybox/top.jpg",
        "../textures/skybox/bottom.jpg",
        "../textures/skybox/front.jpg",
        "../textures/skybox/back.jpg"
    };

    //Create cumbe map texture object
    glGenTextures(1, &m_iSkyboxTexture);
    //Bind the cubmap
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_iSkyboxTexture);

    //Load the image and save it for every side of the cubmap
    for (unsigned int i = 0; i < m_faces.size(); i++)
    {
        m_cSkyboxTextureData = stbi_load(m_faces[i].c_str(), &m_iWidth, &m_iHeight, &m_iChannels, 0);
        if (m_cSkyboxTextureData)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, m_iWidth, m_iHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, m_cSkyboxTextureData);
            stbi_image_free(m_cSkyboxTextureData);
        }
        else
        {
            CErrorHandler::ErrorMessage(16, "Couldn't initialize skybox shader!");
            stbi_image_free(m_cSkyboxTextureData);
            return -16;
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
    glDeleteTextures(1, &m_iFirstTexture);
    glDeleteTextures(1, &m_iSecondTexture);
    glDeleteTextures(1, &m_iSkyboxTexture);
}
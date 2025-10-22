#include "../Texture.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"
#include<iostream>
#include<string>
#include <vector>

void CTexture::Initialize(void) 
{
    //Create new texture and bind as active
    glGenTextures(1, &m_iFirstTexture);
    glGenTextures(1, &m_iSecondTexture);
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);

    //Wrapping and filtering configurations 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //Load the image file (and rotate correctly)
    stbi_set_flip_vertically_on_load(true);
    m_cFirstTextureData = stbi_load("../textures/container.jpg", &m_iWidth, &m_iHeight, &m_iChannels, 0);
    m_cSecondTextureData = stbi_load("../textures/awesomeface.png", &m_iWidth, &m_iHeight, &m_iChannels, 0);

    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);
    if (m_cFirstTextureData)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_iWidth, m_iHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, m_cFirstTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "ERROR: Texture1 couldn't be loaded!" << std::endl;
    }

    //Texture 2
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
    if (m_cSecondTextureData)
    {
        GLenum format = (m_iChannels == 4) ? GL_RGBA : GL_RGB;

        glTexImage2D(GL_TEXTURE_2D, 0, format, m_iWidth, m_iHeight, 0, format, GL_UNSIGNED_BYTE, m_cSecondTextureData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "ERROR: Texture2 couldn't be loaded!" << std::endl;
    }

    //Clean up image data
    stbi_image_free(m_cFirstTextureData);
    stbi_image_free(m_cSecondTextureData);
}

void CTexture::Run(void)
{
    //Activate texture 1 and bind it
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_iFirstTexture);

    //Activate texture 2 and bind it
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_iSecondTexture);
}

unsigned int CTexture::LoadSkybox()
{
    m_faces = 
    {
        "../textures/skybox/right.jpg",
        "../textures/skybox/left.jpg",
        "../textures/skybox/top.jpg",
        "../textures/skybox/bottom.jpg",
        "../textures/skybox/front.jpg",
        "../textures/skybox/back.jpg"
    };

    glGenTextures(1, &m_iSkyboxTexture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_iSkyboxTexture);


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
            std::cerr << "Cubemap failed to load at path: " << m_faces[i] << std::endl;
            stbi_image_free(m_cSkyboxTextureData);
        }
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return m_iSkyboxTexture;
}

void CTexture::Finalize(void)
{
    glDeleteTextures(1, &m_iFirstTexture);
    glDeleteTextures(1, &m_iSecondTexture);
    glDeleteTextures(1, &m_iSkyboxTexture);
}
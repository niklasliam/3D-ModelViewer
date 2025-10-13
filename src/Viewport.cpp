#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"

void CViewport::Initialize(void)
{
    //Check for program runtime
	m_bIsRunning = true;

	window.Initialize();
}

int CViewport::Run(void)
{
    if (window.Run() < 0) return -1;

    //Read vertex and fragment shader files and compile them
    if (!shader.LoadFromFiles("C:/Users/nikla/source/repos/3D-ModelViewer/shaders/default.vert",
        "C:/Users/nikla/source/repos/3D-ModelViewer/shaders/default.frag"))
    {
        std::cerr << "ERROR: Couldn't load shader data!" << std::endl;
        return -2;
    }

    shader.Initialize();

    mesh.Initialize();

    //Create new texture and bind as active
    unsigned int texture1, texture2;
    glGenTextures(1, &texture1);
    glGenTextures(1, &texture2);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glBindTexture(GL_TEXTURE_2D, texture2);

    //Wrapping and filtering configurations 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //Load the image file (and rotate correctly)
    stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char* data1 = stbi_load("C:/Users/nikla/source/repos/3D-ModelViewer/textures/container.jpg", &width, &height, &nrChannels, 0);
    unsigned char* data2 = stbi_load("C:/Users/nikla/source/repos/3D-ModelViewer/textures/awesomeface.png", &width, &height, &nrChannels, 0);
    
    glBindTexture(GL_TEXTURE_2D, texture1);
    if (data1)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data1);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "ERROR: Texture1 couldn't be loaded!" << std::endl;
    }

    //Texture 2
    glBindTexture(GL_TEXTURE_2D, texture2);
    if (data2)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data2);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "ERROR: Texture2 couldn't be loaded!" << std::endl;
    }

    //Clean up image data
    stbi_image_free(data1);
    stbi_image_free(data2);

    //Get window object
    GLFWwindow* pGLFWWindow = window.GetGLFWWindow();

    while (!glfwWindowShouldClose(pGLFWWindow))
    {
        //Check input
        glfwPollEvents();

        //Background color
        glClearColor(0.75f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.Run();

        //Activate texture 1 and bind it
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture1);

        //Activate texture 2 and bind it
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture2);

        //Set Uniform, let sampler know wich texture to bind
        int texLoc1 = glGetUniformLocation(shader.GetProgramID(), "ourTexture1");
        glUniform1i(texLoc1, 0); 

        int texLoc2 = glGetUniformLocation(shader.GetProgramID(), "ourTexture2");
        glUniform1i(texLoc2, 1);

        //Set object color
        int objColorLoc = glGetUniformLocation(shader.GetProgramID(), "objectColor");
        glUniform3f(objColorLoc, 1.0f, 1.0f, 1.0f);

        //Draw Mesh
        mesh.Run();

        //Background drawing (no buffering)
        glfwSwapBuffers(pGLFWWindow);
    }

    //Clean up (delete GPU objects)
    mesh.Finalize();
    shader.Finalize();
    glDeleteTextures(1, &texture1);
    glDeleteTextures(1, &texture2);

    return 0;
}

int CViewport::Finalize(void)
{
    //Terminate GLFW and close window
	window.Finalize();
	return 0;
}

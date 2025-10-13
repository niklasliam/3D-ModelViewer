#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"

void CViewport::Initialize(void)
{
	m_bIsRunning = true;
	window.Initialize();
}

int CViewport::Run(void)
{
    /*window.Initialize();*/
    if (window.Run() < 0) return -1;

    if (!shader.LoadFromFiles("C:/Users/nikla/source/repos/3D-ModelViewer/shaders/default.vert",
        "C:/Users/nikla/source/repos/3D-ModelViewer/shaders/default.frag"))
    {
        std::cerr << "ERROR: Couldn't load shader data!" << std::endl;
        return -2;
    }

    // 2. Shader & Mesh initialisieren
    shader.Initialize();
    //shader.Run(); // Shader aktivieren
    mesh.Initialize();

    //Texture
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Wrapping und Filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // stb_image
    stbi_set_flip_vertically_on_load(true);
    int width, height, nrChannels;
    unsigned char* data = stbi_load("C:/Users/nikla/source/repos/3D-ModelViewer/textures/container.jpg", &width, &height, &nrChannels, 0);

    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cerr << "ERROR: Texture couldn't be loaded!" << std::endl;
    }

    stbi_image_free(data);



    // 3. Haupt-Renderloop
    GLFWwindow* pGLFWWindow = window.GetGLFWWindow();

    while (!glfwWindowShouldClose(pGLFWWindow))
    {
        glfwPollEvents();

        // Hintergrundfarbe
        glClearColor(0.75f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Shader aktivieren
        shader.Run();

        // Textur aktivieren und an Texture Unit 0 binden
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        // Uniform setzen: Sampler an Unit 0 binden
        int texLoc = glGetUniformLocation(shader.GetProgramID(), "texture_diffuse");
        glUniform1i(texLoc, 0);

        // Optional: Farbe auf weiß, damit Textur 1:1 erscheint
        int objColorLoc = glGetUniformLocation(shader.GetProgramID(), "objectColor");
        glUniform3f(objColorLoc, 1.0f, 1.0f, 1.0f);

        // Mesh zeichnen
        mesh.Run();

        glfwSwapBuffers(pGLFWWindow);
    }

    // 4. Aufräumen
    mesh.Finalize();
    shader.Finalize();
    glDeleteTextures(1, &texture);
    /*window.Finalize();*/

    return 0;
}

int CViewport::Finalize(void)
{
	window.Finalize();
	return 0;
}

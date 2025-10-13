#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void CViewport::Initialize(void)
{
	m_bIsRunning = true;
	window.Initialize();
}

int CViewport::Run(void)
{
    window.Initialize();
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
        // Mesh zeichnen
        mesh.Run();

        glfwSwapBuffers(pGLFWWindow);
    }

    // 4. Aufräumen
    mesh.Finalize();
    shader.Finalize();
    /*window.Finalize();*/

    return 0;
}

int CViewport::Finalize(void)
{
	window.Finalize();
	return 0;
}

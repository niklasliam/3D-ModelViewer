#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

static void MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    // Hole CViewport über UserPointer
    CViewport* viewport = static_cast<CViewport*>(glfwGetWindowUserPointer(window));
    if (viewport)
        viewport->camera.ProcessMouseMovement((float)xpos, (float)ypos);
}

static void FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    // Vermeide division by zero
    if (height == 0) return;
    glViewport(0, 0, width, height);
}

void CViewport::Initialize(void)
{
    //Check for program runtime
	m_bIsRunning = true;

	window.Initialize();

}


int CViewport::Run(void)
{
    if (window.Run() < 0) return -1;

    //Depth test for 3D
    glEnable(GL_DEPTH_TEST);

    //Read vertex and fragment shader files and compile them
    if (!shader.LoadFromFiles("../shaders/default.vert",
        "../shaders/default.frag"))
    {
        std::cerr << "ERROR: Couldn't load shader data!" << std::endl;
        return -2;
    }

    shader.Initialize();

    mesh.Initialize();

    texture.Initialize();

    transform.Initialize();


    //Get window object
    GLFWwindow* pGLFWWindow = window.GetGLFWWindow();

    camera.Initialize(pGLFWWindow);
    // Damit MouseCallback auf die Camera zugreifen kann
    glfwSetWindowUserPointer(pGLFWWindow, this);
    glfwSetCursorPosCallback(pGLFWWindow, MouseCallback);

    glfwSetFramebufferSizeCallback(pGLFWWindow, FramebufferSizeCallback);
    glfwSetInputMode(pGLFWWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    {
        int w, h;
        glfwGetFramebufferSize(pGLFWWindow, &w, &h);
        if (h == 0) h = 1;
        glViewport(0, 0, w, h);
    }

    while (!glfwWindowShouldClose(pGLFWWindow))
    {
        // Zeit berechnen
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        //Check input
        glfwPollEvents();

        //Close program with ESC
        if (glfwGetKey(pGLFWWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) Finalize();

        //Background color
        glClearColor(0.75f, 0.0f, 1.0f, 1.0f);

        //Clear
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.Run();

        texture.Run();

        //Set Uniform, let sampler know wich texture to bind
        int texLoc1 = glGetUniformLocation(shader.GetProgramID(), "ourTexture1");
        glUniform1i(texLoc1, 0); 

        int texLoc2 = glGetUniformLocation(shader.GetProgramID(), "ourTexture2");
        glUniform1i(texLoc2, 1);

        //Set object color
        int objColorLoc = glGetUniformLocation(shader.GetProgramID(), "objectColor");
        glUniform3f(objColorLoc, 1.0f, 1.0f, 1.0f);

        camera.Run(deltaTime);

        transform.Run(shader, camera);

        //Draw Mesh
        mesh.Run();

        //Background drawing (no buffering)
        glfwSwapBuffers(pGLFWWindow);
    }

    //Clean up (delete GPU objects)
    mesh.Finalize();
    shader.Finalize();
    texture.Finalize();

    return 0;
}

int CViewport::Finalize(void)
{
    //Terminate GLFW and close window
	window.Finalize();
	return 0;
}

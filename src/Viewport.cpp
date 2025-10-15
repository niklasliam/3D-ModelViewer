#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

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
    if (!shader.LoadFromFiles("../shaders/default.vert",
        "../shaders/default.frag"))
    {
        std::cerr << "ERROR: Couldn't load shader data!" << std::endl;
        return -2;
    }

    shader.Initialize();

    mesh.Initialize();

    texture.Initialize();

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

        texture.Run();

        //Set Uniform, let sampler know wich texture to bind
        int texLoc1 = glGetUniformLocation(shader.GetProgramID(), "ourTexture1");
        glUniform1i(texLoc1, 0); 

        int texLoc2 = glGetUniformLocation(shader.GetProgramID(), "ourTexture2");
        glUniform1i(texLoc2, 1);

        //Set object color
        int objColorLoc = glGetUniformLocation(shader.GetProgramID(), "objectColor");
        glUniform3f(objColorLoc, 1.0f, 1.0f, 1.0f);


        glm::mat4 trans = glm::mat4(1.0f);

        // Zuerst rotieren (um Mittelpunkt)
        trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

        // Dann verschieben (optional)
        trans = glm::translate(trans, glm::vec3(0.0f, 0.0f, 0.0f));

        // Skalieren (optional)
        trans = glm::scale(trans, glm::vec3(0.5f, 0.5f, 0.5f));

        // Uniform setzen
        unsigned int transformLoc = glGetUniformLocation(shader.GetProgramID(), "transform");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));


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

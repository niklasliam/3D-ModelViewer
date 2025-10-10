#include "../Window.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void CWindow::Initialize(void)
{
	glfwInit(); //API Init

	//Configurations
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

int32_t CWindow::Run(void)
{
	//Hauptfenster unserer 3D App
	GLFWwindow* pWindow = glfwCreateWindow(1700, 900, "Ununited", nullptr, nullptr);

	//Error Handling
	if (pWindow == nullptr)
	{
		std::cerr << "ERROR 1: Window Creation failed!" << std::endl;
		glfwTerminate();
		return -1;
	}

	//Erstelle Objekt ist definitiv unser Hauptfenster -> OpenGL wird informiert
	glfwMakeContextCurrent(pWindow);

	//Zugriff auf Windows OS über Glad, GLFW wird an Glad gebindet
	if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
	{
		std::cerr << "ERROR 2: Glad Binding failed!" << std::endl;
		glfwTerminate();
		return -2;
	}

	while (!glfwWindowShouldClose(pWindow))
	{
		glfwPollEvents();

		//Hintergrund
		glClearColor(0.75f, 0.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glfwSwapBuffers(pWindow);
	}
	glfwDestroyWindow(pWindow);
	return 0;
}

int32_t CWindow::Finalize(void)
{
	glfwTerminate(); //API Fin
	return 0;
}

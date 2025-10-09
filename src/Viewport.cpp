#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void CViewport::Initialize(void)
{
	m_bIsRunning = true;

	glfwInit(); //API Init

	//Configurations
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}

int CViewport::Run(void)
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

	//Vertex Input:
	
	//Define Vertices of Triangle
	float vertices[] = 
	{
	0.5f,  0.5f, 0.0f,   // 0 top right
	0.5f, -0.5f, 0.0f,   // 1 bottom right
   -0.5f, -0.5f, 0.0f,   // 2 bottom left
   -0.5f,  0.5f, 0.0f    // 3 top left
	};

	unsigned int indices[] = 
	{
		0, 1, 3,   // first triangle
		1, 2, 3    // second triangle
	};


	//Create the Vertex Buffer Objects
	unsigned int VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	// VAO binden
	glBindVertexArray(VAO);

	// VBO binden & Vertexdaten hochladen
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// EBO binden & Indexdaten hochladen
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// Vertex Attribute konfigurieren
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// Optional unbinden (EBO bleibt mit VAO verknüpft!)
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	
	//Vertex Shader:

	//Compile the Vertex Shader
	const char* vertexShaderSource = "#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"void main()\n"
		"{\n"
		"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
		"}\0";

	//Create Shader Object
	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);

	//Attach the Shader Source Code to the Shader object and compile
	glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
	glCompileShader(vertexShader);

	//Check if compilation was successfull
	int  success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);


	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	//Fragment Shader:

	//Compile the Fragment Shader
	const char* fragmentShaderSource = "#version 330 core\n"
		"out vec4 FragColor;\n"
		"void main()\n"
		"{\n"
		"   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
		"}\n\0";

	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	//Shader Program:

	//Create the Program object
	unsigned int shaderProgram;
	shaderProgram = glCreateProgram();

	//Attach the previously compiled shaders to the program object and link them
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	//Check if compilation was successfull
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success) 
	{
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cout << "ERROR::LINKING::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	//Program object to be activated
	glUseProgram(shaderProgram);

	//Delete Shader Objects, once they were linked
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	//Linking Vertex Attributes:

	//Tell OpenGL how to interprete Vertex data
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// 0. copy our vertices array in a buffer for OpenGL to use
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	// 1. then set the vertex attributes pointers
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
	// 2. use our shader program when we want to render an object
	glUseProgram(shaderProgram);

	// note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
	glBindBuffer(GL_ARRAY_BUFFER, 0);

    while (m_bIsRunning && !glfwWindowShouldClose(pWindow))
    {
        glfwPollEvents();

        //Hintergrund
        glClearColor(0.75f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		glfwSwapBuffers(pWindow);
    }

    glfwDestroyWindow(pWindow);
    return 0;
}

int CViewport::Finalize(void)
{
	glfwTerminate(); //API Fin
	return 0;
}

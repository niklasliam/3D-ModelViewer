#include "Viewport.h"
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

	//Dreiecke erstellen
	float vertices[] = {
	 0.0f,  0.5f, 0.0f,  //oben
	-0.5f, -0.5f, 0.0f,  //links unten
	 0.5f, -0.5f, 0.0f   //rechts unten
	};

	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    //Layout: 3 floats pro Vertex -> (x,y,z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    //Build Shader
    const char* vertexShaderSource = R"(
        #version 450 core
        layout (location = 0) in vec3 aPos;
        void main() {
            gl_Position = vec4(aPos, 1.0);
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 450 core
        out vec4 FragColor;
        void main() {
            FragColor = vec4(1.0, 0.0, 0.0, 1.0); // rot
        }
    )";

    auto compileShader = [](GLenum type, const char* src) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &src, NULL);
        glCompileShader(shader);
        return shader;
        };
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);

    glDeleteShader(vs);
    glDeleteShader(fs);

    //Loop
    while (m_bIsRunning && !glfwWindowShouldClose(pWindow))
    {
        glfwPollEvents();

        //Hintergrund
        glClearColor(0.75f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        //NEU: Dreieck zeichnen
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(pWindow);
    }

    //Cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(pWindow);
    return 0;
}

int CViewport::Finalize(void)
{
	glfwTerminate(); //API Fin
	return 0;
}

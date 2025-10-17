#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void CViewport::MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    CViewport* viewport = static_cast<CViewport*>(glfwGetWindowUserPointer(window));
    if (viewport)
        viewport->GetCamera()->ProcessMouseMovement((float)xpos, (float)ypos);
}

void CViewport::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    if (height == 0) return;
    glViewport(0, 0, width, height);
}

void CViewport::Initialize(void)
{
    //Check for program runtime
	m_bIsRunning = true;

    m_pWindow = nullptr;
    if (m_pWindow == nullptr) m_pWindow = new CWindow();
    if (m_pWindow != nullptr) m_pWindow->Initialize(); 
}


int CViewport::Run(void)
{
    if (m_pWindow != nullptr) if (m_pWindow->Run() < 0) return -1; 

    //Depth test for 3D
    glEnable(GL_DEPTH_TEST);

    m_pShader = nullptr;
    if (m_pShader == nullptr) m_pShader = new CShader();
    
    if (m_pShader != nullptr)
    {
        //Read vertex and fragment shader files and compile them
        if (!m_pShader->LoadFromFiles("../shaders/default.vert", "../shaders/default.frag"))
        {
            std::cerr << "ERROR: Couldn't load shader data!" << std::endl;
            return -2;
        }
    }
    
    if (m_pShader != nullptr) m_pShader->Initialize();

    m_pMesh = nullptr;
    if (m_pMesh == nullptr) m_pMesh = new CMesh();
    if (m_pMesh != nullptr) m_pMesh->Initialize();
    
    
    m_pTexture = nullptr;
    if (m_pTexture == nullptr) m_pTexture = new CTexture();
    if (m_pTexture != nullptr) m_pTexture->Initialize();

    m_pTransform = nullptr;
    if (m_pTransform == nullptr) m_pTransform = new CTransform();
    if (m_pTransform != nullptr) m_pTransform->Initialize();

    //Get window object
    GLFWwindow* pGLFWWindow = nullptr;
    if (m_pWindow != nullptr)  pGLFWWindow = m_pWindow->GetGLFWWindow();
       
    m_pCamera = nullptr;
    if (m_pCamera == nullptr) m_pCamera = new CCamera();
    if (m_pCamera != nullptr) m_pCamera->Initialize(pGLFWWindow);

    // Damit MouseCallback auf die Camera zugreifen kann
    glfwSetWindowUserPointer(pGLFWWindow, this);
    glfwSetCursorPosCallback(pGLFWWindow, MouseCallback);

    glfwSetFramebufferSizeCallback(pGLFWWindow, FramebufferSizeCallback);
    glfwSetInputMode(pGLFWWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    
    glfwGetFramebufferSize(pGLFWWindow, &m_iScreenWidth, &m_iScreenHeight);
    if (m_iScreenHeight == 0) m_iScreenHeight = 1;
    glViewport(0, 0, m_iScreenWidth, m_iScreenHeight);
    

    while (!glfwWindowShouldClose(pGLFWWindow))
    {
        //Get time
        m_fCurrentFrame = glfwGetTime();
        m_fDeltaTime = m_fCurrentFrame - m_fLastFrame;
        m_fLastFrame = m_fCurrentFrame;

        //Check input
        glfwPollEvents();

        //Close program with ESC
        if (glfwGetKey(pGLFWWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) Finalize();

        //Background color
        glClearColor(0.75f, 0.0f, 1.0f, 1.0f);

        //Clear
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (m_pShader != nullptr) m_pShader->Run();

        if (m_pTexture != nullptr) m_pTexture->Run();

        if (m_pShader != nullptr)
        {
            //Set Uniform, let sampler know wich texture to bind
            m_iFirstTexture = glGetUniformLocation(m_pShader->GetProgramID(), "ourTexture1");
            glUniform1i(m_iFirstTexture, 0);

            m_iSecondTexture = glGetUniformLocation(m_pShader->GetProgramID(), "ourTexture2");
            glUniform1i(m_iSecondTexture, 1);

            //Set object color
            m_iObjectColor = glGetUniformLocation(m_pShader->GetProgramID(), "objectColor");
            glUniform3f(m_iObjectColor, 1.0f, 1.0f, 1.0f);
        }

        if (m_pCamera != nullptr) m_pCamera->Run(m_fDeltaTime);

        if (m_pTransform != nullptr) m_pTransform->Run(*m_pShader, *m_pCamera);


        //Draw Mesh
        if (m_pMesh != nullptr) m_pMesh->Run();

        //Background drawing (no buffering)
        glfwSwapBuffers(pGLFWWindow);
    }

    if (m_pTransform != nullptr)
    {
        delete m_pTransform;
        m_pTransform = nullptr;
    }

    //Clean up (delete GPU objects)
    if (m_pTexture != nullptr) m_pTexture->Finalize();
    if (m_pTexture != nullptr)
    {
        delete m_pTexture;
        m_pTexture = nullptr;
    }

    if (m_pMesh != nullptr) m_pMesh->Finalize();
    if (m_pMesh != nullptr)
    {
        delete m_pMesh;
        m_pMesh = nullptr;
    }

    if (m_pShader != nullptr) m_pShader->Finalize();
    if (m_pShader != nullptr)
    {
        delete m_pShader;
        m_pShader = nullptr;
    }
    return 0;
}

int CViewport::Finalize(void)
{
    //Terminate GLFW and close window
    if (m_pWindow != nullptr) m_pWindow->Finalize();
    if (m_pWindow != nullptr)
    {
        delete m_pWindow;
        m_pWindow = nullptr;
    }
	return 0;
}

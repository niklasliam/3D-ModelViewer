#include "../Engine.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../ErrorHandler.h"


/// <summary>
/// On mouse movement GLFWwindow will automatically call 
/// the camera to calculate and track movement.
/// </summary>
/// <param name="window">The window for the application</param>
/// <param name="xpos">The mouse position for x</param>
/// <param name="ypos">The mouse position for y</param>
void CEngine::MouseCallback(GLFWwindow* a_window, double a_xposition, double a_yposition)
{
    //To get the user pointer onto the viewport object
    CEngine* p_engine = static_cast<CEngine*>(glfwGetWindowUserPointer(a_window));
    //If user pointer is valid, mouse movement will be registered by camera and current position will be calculated
    if (p_engine) p_engine->GetCamera()->ProcessMouseMovement((float)a_xposition, (float)a_yposition);
}

/// <summary>
/// This method is called upon changing window size, 
/// so OpenGL needs to know how big the viewable area inside of the window is.
/// </summary>
/// <param name="window">The application window</param>
/// <param name="width">The window width</param>
/// <param name="height">The window height</param>
void CEngine::FramebufferSizeCallback(GLFWwindow* a_window, int32_t a_width, int32_t a_height)
{
    //Errorhandling if window height happened to be 0
    if (a_height == 0) return;
    //Newly set the viewable area inside of the window
    glViewport(0, 0, a_width, a_height);
}

int32_t CEngine::Initialize(void)
{
    //Check for program runtime
	m_bIsRunning = true;

    m_pViewport = nullptr;
    if (m_pViewport == nullptr) m_pViewport = new CViewport();
    if (m_pViewport != nullptr) m_pViewport->Initialize(); 
    else
    {
        CErrorHandler::ErrorMessage(2, "Couldn't initialize Viewport!");
        return -2;
    }
}


int32_t CEngine::Run(void)
{
    if (m_pViewport != nullptr) if (m_pViewport->CreateWindow() < 0) 
    {
        CErrorHandler::ErrorMessage(3, "Viewport wasn't able to run!");
        return -3;
    }
       

    //Depth test for 3D
    glEnable(GL_DEPTH_TEST);

    m_pShader = nullptr;
    if (m_pShader == nullptr) m_pShader = new CShader();
    
    if (m_pShader != nullptr)
    {
        //Read vertex and fragment shader files and compile them
        if (!m_pShader->LoadFromFiles("../shaders/default.vert", "../shaders/default.frag"))
        {
            CErrorHandler::ErrorMessage(6, "Failed to load main object shader!");
            return -6;
        }
    }
    
    if (m_pShader != nullptr) m_pShader->Initialize();
    else
    {
        CErrorHandler::ErrorMessage(9, "Couldn't initialize shader!");
        return -9;
    }

    m_pMesh = nullptr;
    if (m_pMesh == nullptr) m_pMesh = new CMesh();
    if (m_pMesh != nullptr) m_pMesh->Initialize();
    else
    {
        CErrorHandler::ErrorMessage(11, "Couldn't initialize mesh!");
        return -11;
    }
    
    m_pLight = nullptr;
    if (m_pLight == nullptr) m_pLight = new CLight();
    if (m_pLight != nullptr) m_pLight->Initialize();
    else
    {
        CErrorHandler::ErrorMessage(12, "Couldn't initialize light!");
        return -12;
    }
    
   m_pSkyBoxShader = nullptr;
   if (m_pSkyBoxShader == nullptr) m_pSkyBoxShader = new CShader();
   if (m_pSkyBoxShader != nullptr)
   {
       if (!m_pSkyBoxShader->LoadFromFiles("../shaders/skybox.vert", "../shaders/skybox.frag"))
       {
           CErrorHandler::ErrorMessage(13, "Failed to load skybox shader!");
           return -13;
       }
       m_pSkyBoxShader->Initialize();
   }
   else
   {
       CErrorHandler::ErrorMessage(14, "Couldn't initialize skybox shader!");
       return -14;
   }

   m_pSkybox = nullptr;
   if (m_pSkybox == nullptr) m_pSkybox = new CSkyBox();
   if (m_pSkybox != nullptr) m_pSkybox->Initialize();
   else
   {
       CErrorHandler::ErrorMessage(15, "Couldn't initialize skybox!");
       return -15;
   }

   m_pTexture = nullptr;
   if (m_pTexture == nullptr) m_pTexture = new CTexture();

   if(m_pTexture != nullptr) m_iSkyboxTexture = m_pTexture->LoadSkybox();
   else
   {
       CErrorHandler::ErrorMessage(17, "Couldn't load skybox texture!");
       return -17;
   }

   if (m_pTexture != nullptr) m_pTexture->Initialize();
   else 
   {
       CErrorHandler::ErrorMessage(20, "Couldn't initialize the texture!");
       return -20;
   }
 
   m_pTransform = nullptr;
   if (m_pTransform == nullptr) m_pTransform = new CTransform();
   if (m_pTransform != nullptr) m_pTransform->Initialize();
   else
   {
       CErrorHandler::ErrorMessage(21, "Couldn't initialize the transform!");
       return -21;
   }


    //Get window object
    GLFWwindow* pGLFWWindow = nullptr;
    if (m_pViewport != nullptr)  pGLFWWindow = m_pViewport->GetGLFWWindow();
    else
    {
        CErrorHandler::ErrorMessage(22, "Couldn't fetch GLFWWindow!");
        return -22;
    }


       
    m_pCamera = nullptr;
    if (m_pCamera == nullptr) m_pCamera = new CCamera();
    if (m_pCamera != nullptr) m_pCamera->Initialize(pGLFWWindow);
    else
    {
        CErrorHandler::ErrorMessage(23, "Couldn't initialize Camera!");
        return -23;
    }

    //Save the user pointer to the viewport object
    glfwSetWindowUserPointer(pGLFWWindow, this);
    //Tell GLFW that there is mouse movement so call MouseCallback
    glfwSetCursorPosCallback(pGLFWWindow, MouseCallback);

    //Tell GLFW to call FramebufferSizeCallback when window size changes
    glfwSetFramebufferSizeCallback(pGLFWWindow, FramebufferSizeCallback);
    //Deactivate the visibility of the user pointer inside of the apllication
    glfwSetInputMode(pGLFWWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    //Get the current window stats and save them
    glfwGetFramebufferSize(pGLFWWindow, &m_iScreenWidth, &m_iScreenHeight);
    //Screenheight cant be 0
    if (m_iScreenHeight == 0) m_iScreenHeight = 1;
    //Set the viewable OpenGL area to the window size
    glViewport(0, 0, m_iScreenWidth, m_iScreenHeight);
    

    while (!glfwWindowShouldClose(pGLFWWindow))
    {
        //Get current time since GLFW start, to calculate tim inbetween frames
        m_fCurrentFrame = glfwGetTime();
        //How much time passed between last frame an now
        m_fDeltaTime = static_cast<float>(m_fCurrentFrame - m_fLastFrame);
        //Change the last frame to the current one for new calculations
        m_fLastFrame = m_fCurrentFrame;

        //Check input
        glfwPollEvents();


        //Close program with ESC
        if (glfwGetKey(pGLFWWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(pGLFWWindow, true);
        //Clear
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        //Draw Skybox
        if (m_pSkyBoxShader != nullptr && m_pSkybox != nullptr)
        {         
            m_pSkybox->Render(*m_pSkyBoxShader, *m_pCamera, m_iSkyboxTexture, m_iScreenWidth, m_iScreenHeight);
        }
        else
        {
            CErrorHandler::ErrorMessage(24, "Couldn't run the skybox!");
            return -24;
        }


        if (m_pShader != nullptr) m_pShader->Activate();
        else 
        {
            CErrorHandler::ErrorMessage(25, "Couldn't initialize Camera!");
            return -25;
        }

        if (m_pTexture != nullptr) m_pTexture->ActivateTextures();
        else
        {
            CErrorHandler::ErrorMessage(26, "Couldn't run the texture!");
            return -26;
        }

        if (m_pShader != nullptr)
        {
            //Set Uniform, let sampler know wich texture to bind
            m_iFirstTexture = glGetUniformLocation(m_pShader->GetProgramID(), "ourTexture1");
            glUniform1i(m_iFirstTexture, 0);

            m_iSecondTexture = glGetUniformLocation(m_pShader->GetProgramID(), "ourTexture2");
            glUniform1i(m_iSecondTexture, 1);

            //Set object color 
            m_iObjectColor = glGetUniformLocation(m_pShader->GetProgramID(), "objectColor");
            glUniform3f(m_iObjectColor, 1, 1, 1);
        }

        if (m_pCamera != nullptr) m_pCamera->MoveCamera(m_fDeltaTime);
        else
        {
            CErrorHandler::ErrorMessage(27, "Couldn't run the camera!");
            return -27;
        }

        if (m_pTransform != nullptr) m_pTransform->Calculate(*m_pShader, *m_pCamera);
        else
        {
            CErrorHandler::ErrorMessage(28, "Couldn't run the transform!");
            return -28;
        }

        //Draw Mesh
        if (m_pMesh != nullptr) m_pMesh->RenderAndConfigure();
        else
        {
            CErrorHandler::ErrorMessage(29, "Couldn't run the mesh!");
            return -29;
        }
        glUseProgram(m_pShader->GetProgramID());


        if (m_pLight != nullptr) m_pLight->RenderAndUpdate(*m_pShader, *m_pCamera, m_iScreenWidth, m_iScreenHeight);
        else
        {
            CErrorHandler::ErrorMessage(33, "Couldn't run light");
            return -33;
        }

        //Background drawing (no buffering)
        glfwSwapBuffers(pGLFWWindow);
    }
    return 0;
}

int32_t CEngine::Finalize(void)
{
    if (m_pViewport != nullptr) m_pViewport->Finalize();
    if (m_pShader != nullptr) m_pShader->Finalize();
    if (m_pMesh != nullptr) m_pMesh->Finalize();
    if (m_pLight != nullptr) m_pLight->Finalize();
    if(m_pSkybox != nullptr) m_pSkybox->Finalize();
    if (m_pTexture != nullptr) m_pTexture->Finalize();

    if (m_pCamera != nullptr)
    {
        delete m_pCamera;
        m_pCamera = nullptr;
    }

    if (m_pViewport != nullptr)
    {
        delete m_pViewport;
        m_pViewport = nullptr;
    }

    if (m_pShader != nullptr)
    {
        delete m_pShader;
        m_pShader = nullptr;
    }

    if (m_pMesh != nullptr)
    {
        delete m_pMesh;
        m_pMesh = nullptr;
    }

    if (m_pLight != nullptr)
    {
        delete m_pLight;
        m_pLight = nullptr;
    }

    if (m_pSkyBoxShader != nullptr)
    {
        delete m_pSkyBoxShader;
        m_pSkyBoxShader = nullptr;
    }

    if (m_pSkybox != nullptr)
    {
        delete m_pSkybox;
        m_pSkybox = nullptr;
    }

    if (m_pTexture != nullptr)
    {
        delete m_pTexture;
        m_pTexture = nullptr;
    }

    if (m_pTransform != nullptr)
    {
        delete m_pTransform;
        m_pTransform = nullptr;
    }

	return 0;
}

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
    if (a_height == M_I_VALUE_ZERO) return;
    //Newly set the viewable area inside of the window
    glViewport(M_I_VALUE_ZERO, M_I_VALUE_ZERO, a_width, a_height);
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
        CErrorHandler::ErrorMessage(M_I_MESSAGE_TWO, M_S_INIVIEW_CMD);
        return M_I_ERROR_TWO;
    }
    return M_I_VALUE_ZERO;
}


int32_t CEngine::Run(bool testFrame)
{
    if (testFrame) glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    if (m_pViewport != nullptr) if (m_pViewport->CreateWindow() < M_I_VALUE_ZERO)
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_THREE, M_S_RUNVIEW_CMD);
        return M_I_ERROR_THREE;
    }
       

    //Depth test for 3D
    glEnable(GL_DEPTH_TEST);

    m_pShader = nullptr;
    if (m_pShader == nullptr) m_pShader = new CShader();
    
    if (m_pShader != nullptr)
    {
        //Read vertex and fragment shader files and compile them
        if (!m_pShader->LoadFromFiles(M_S_SHDRVRT_CMD, M_S_SHDRFRG_CMD))
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_SIX, M_S_MAINSHD_CMD);
            return M_I_ERROR_SIX;
        }
    }
    
    if (m_pShader) { if (m_pShader->Initialize() != 0) return M_I_ERROR_NINE; }
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_NINE, M_S_INISHDR_CMD);
        return M_I_ERROR_NINE;
    }

    m_pMesh = nullptr;
    if (m_pMesh == nullptr) m_pMesh = new CMesh();
    if (m_pMesh != nullptr) m_pMesh->Initialize();
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_ELEVEN, M_S_INIMESH_CMD);
        return M_I_ERROR_ELEVEN;
    }
    
    m_pLight = nullptr;
    if (m_pLight == nullptr) m_pLight = new CLight();
    if (m_pLight) { if (!m_pLight->Initialize()) return M_I_ERROR_TWELVE; }
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_TWELVE, M_S_INILGHT_CMD);
        return M_I_ERROR_TWELVE;
    }
    
   m_pSkyBoxShader = nullptr;
   if (m_pSkyBoxShader == nullptr) m_pSkyBoxShader = new CShader();
   if (m_pSkyBoxShader != nullptr)
   {
       if (!m_pSkyBoxShader->LoadFromFiles(M_S_SKBXVRT_CMD, M_S_SKBXFRG_CMD))
       {
           CErrorHandler::ErrorMessage(M_I_MESSAGE_THIRTEEN, M_S_SKBXSHD_CMD);
           return M_I_ERROR_THIRTEEN;
       }
       if (m_pSkyBoxShader->Initialize() != 0) return M_I_ERROR_THIRTEEN;
   }
   else
   {
       CErrorHandler::ErrorMessage(M_I_MESSAGE_FOURTEEN, M_S_INISKBX_CMD);
       return -M_I_ERROR_FOURTEEN;
   }

   m_pSkybox = nullptr;
   if (m_pSkybox == nullptr) m_pSkybox = new CSkyBox();
   if (m_pSkybox != nullptr) m_pSkybox->Initialize();
   else
   {
       CErrorHandler::ErrorMessage(M_I_MESSAGE_FIFTEEN, M_S_INISKYB_CMD);
       return M_I_ERROR_FIFTEEN;
   }

   m_pTexture = nullptr;
   if (m_pTexture == nullptr) m_pTexture = new CTexture();

   if (m_pTexture)
   {
       const auto skybox = m_pTexture->LoadSkybox();
       if (skybox <= 0) return M_I_ERROR_SEVENTEEN;
       m_iSkyboxTexture = skybox;
   }
   else
   {
       CErrorHandler::ErrorMessage(M_I_MESSAGE_SEVENTEEN, M_S_SKBXTXT_CMD);
       return M_I_ERROR_SEVENTEEN;
   }

   if (m_pTexture) { const auto result = m_pTexture->Initialize(); if (result != 0) return result; }
   else 
   {
       CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTY, M_S_INITTXT_CMD);
       return M_I_ERROR_TWENTY;
   }
 
   m_pTransform = nullptr;
   if (m_pTransform == nullptr) m_pTransform = new CTransform();
   if (m_pTransform != nullptr) m_pTransform->Initialize();
   else
   {
       CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYONE, M_S_INITRNS_CMD);
       return M_I_ERROR_TWENTYONE;
   }


    //Get window object
    GLFWwindow* pGLFWWindow = nullptr;
    if (m_pViewport != nullptr)  pGLFWWindow = m_pViewport->GetGLFWWindow();
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYTWO, M_S_GLFWWND_CMD);
        return M_I_ERROR_TWENTYTWO;
    }


       
    m_pCamera = nullptr;
    if (m_pCamera == nullptr) m_pCamera = new CCamera();
    if (m_pCamera != nullptr) m_pCamera->Initialize(pGLFWWindow);
    else
    {
        CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYTHREE, M_S_INITCAM_CMD);
        return M_I_ERROR_TWENTYTHREE;
    }

    //Save the user pointer to the viewport object
    glfwSetWindowUserPointer(pGLFWWindow, this);
    //Tell GLFW that there is mouse movement so call MouseCallback
    glfwSetCursorPosCallback(pGLFWWindow, MouseCallback);

    //Tell GLFW to call FramebufferSizeCallback when window size changes
    glfwSetFramebufferSizeCallback(pGLFWWindow, FramebufferSizeCallback);
    //Deactivate the visibility of the user pointer inside of the apllication
    if (!testFrame) glfwSetInputMode(pGLFWWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    //Get the current window stats and save them
    glfwGetFramebufferSize(pGLFWWindow, &m_iScreenWidth, &m_iScreenHeight);
    //Screenheight cant be 0
    if (m_iScreenHeight == M_I_VALUE_ZERO) m_iScreenHeight = M_I_VALUE_ONE;
    //Set the viewable OpenGL area to the window size
    glViewport(M_I_VALUE_ZERO, M_I_VALUE_ZERO, m_iScreenWidth, m_iScreenHeight);
    

    int frame = 0;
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
            CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYFOUR, M_S_RUNSKBX_CMD);
            return M_I_ERROR_TWENTYFOUR;
        }


        if (m_pShader != nullptr) m_pShader->Activate();
        else 
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYFIVE, M_S_INITCAM_CMD);
            return M_I_ERROR_TWENTYFIVE;
        }

        if (m_pTexture != nullptr) m_pTexture->ActivateTextures();
        else
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYSIX, M_S_RUNTEXT_CMD);
            return M_I_ERROR_TWENTYSIX;
        }

        if (m_pShader != nullptr)
        {
            //Set Uniform, let sampler know wich texture to bind
            m_iFirstTexture = glGetUniformLocation(m_pShader->GetProgramID(), M_S_TEXTUONE_CMD);
            glUniform1i(m_iFirstTexture, M_I_VALUE_ZERO);

            m_iSecondTexture = glGetUniformLocation(m_pShader->GetProgramID(), M_S_TEXTUTWO_CMD);
            glUniform1i(m_iSecondTexture, M_I_VALUE_ONE);

            //Set object color 
            m_iObjectColor = glGetUniformLocation(m_pShader->GetProgramID(), M_S_TEXTOBJT_CMD);
            glUniform3f(m_iObjectColor, M_I_VALUE_ONE, M_I_VALUE_ONE, M_I_VALUE_ONE);
        }

        if (m_pCamera != nullptr) m_pCamera->MoveCamera(m_fDeltaTime);
        else
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYSEVEN, M_S_RUNCAME_CMD);
            return M_I_ERROR_TWENTYSEVEN;
        }

        if (m_pTransform != nullptr) m_pTransform->Calculate(*m_pShader, *m_pCamera);
        else
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYEIGHT, M_S_RUNTRNS_CMD);
            return M_I_ERROR_TWENTYEIGHT;
        }

        //Draw Mesh
        if (m_pMesh != nullptr) m_pMesh->RenderAndConfigure();
        else
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_TWENTYNINE, M_S_RUNMESH_CMD);
            return M_I_ERROR_TWENTYNINE;
        }
        glUseProgram(m_pShader->GetProgramID());


        if (m_pLight != nullptr) m_pLight->RenderAndUpdate(*m_pShader, *m_pCamera, m_iScreenWidth, m_iScreenHeight);
        else
        {
            CErrorHandler::ErrorMessage(M_I_MESSAGE_THIRTYTHREE, M_S_RUNLGHT_CMD);
            return M_I_ERROR_THIRTYTHREE;
        }

        // Sample the back buffer after two warm-up frames.
        if (testFrame && ++frame == 3)
        {
            unsigned char rgb[3] = {};
            glReadBuffer(GL_BACK);
            int minSum = 765, maxSum = 0;
            glPixelStorei(GL_PACK_ALIGNMENT, 1);
            for (int y = 1; y < 16; ++y)
                for (int x = 1; x < 16; ++x)
                {
                    glReadPixels(x * m_iScreenWidth / 16, y * m_iScreenHeight / 16,
                                 1, 1, GL_RGB, GL_UNSIGNED_BYTE, rgb);
                    const int sum = rgb[0] + rgb[1] + rgb[2];
                    if (sum < minSum) minSum = sum;
                    if (sum > maxSum) maxSum = sum;
                }
            std::cout << "Frame RGB sum range " << minSum << " to " << maxSum << std::endl;
            if (glGetError() != GL_NO_ERROR || maxSum - minSum < 10) return 1;
            glfwSetWindowShouldClose(pGLFWWindow, GLFW_TRUE);
        }
        glfwSwapBuffers(pGLFWWindow);
    }
    return M_I_VALUE_ZERO;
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

	return M_I_VALUE_ZERO;
}

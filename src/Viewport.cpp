#include "../Viewport.h"
#include <cstdint>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


/// <summary>
/// On mouse movement GLFWwindow will automatically call 
/// the camera to calculate and track movement.
/// </summary>
/// <param name="window">The window for the application</param>
/// <param name="xpos">The mouse position for x</param>
/// <param name="ypos">The mouse position for y</param>
void CViewport::MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    //To get the user pointer onto the viewport object
    CViewport* viewport = static_cast<CViewport*>(glfwGetWindowUserPointer(window));
    //If user pointer is valid, mouse movement will be registered by camera and current position will be calculated
    if (viewport) viewport->GetCamera()->ProcessMouseMovement((float)xpos, (float)ypos);
}

/// <summary>
/// This method is called upon changing window size, 
/// so OpenGL needs to know how big the viewable area inside of the window is.
/// </summary>
/// <param name="window">The application window</param>
/// <param name="width">The window width</param>
/// <param name="height">The window height</param>
void CViewport::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    //Errorhandling if window height happened to be 0
    if (height == 0) return;
    //Newly set the viewable area inside of the window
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
    
    m_pLightShader = nullptr;
    if (m_pLightShader == nullptr) m_pLightShader = new CShader();
    if (m_pLightShader != nullptr) m_pLightShader->LoadFromFiles("../shaders/light.vert", "../shaders/light.frag");
    if (m_pLightShader != nullptr) m_pLightShader->Initialize();

    m_pLightCube = nullptr;
   if (m_pLightCube == nullptr) m_pLightCube = new CMesh();
   if (m_pLightCube != nullptr) m_pLightCube->CreateLightCube();
    
   m_pSkyBoxShader = nullptr;
   if (m_pSkyBoxShader == nullptr) m_pSkyBoxShader = new CShader();
   if (m_pSkyBoxShader != nullptr)
   {
       if (!m_pSkyBoxShader->LoadFromFiles("../shaders/skybox.vert", "../shaders/skybox.frag"))
       {
           std::cerr << "ERROR: Couldn't load sky shader data!" << std::endl;
           return -3;
       }
       m_pSkyBoxShader->Initialize();
   }

   m_pSkybox = nullptr;
   if (m_pSkybox == nullptr) m_pSkybox = new CSkyBox();
   if (m_pSkybox != nullptr) m_pSkybox->Initialize();

   std::vector<std::string> faces
   {
       "../textures/skybox/right.jpg",
       "../textures/skybox/left.jpg",
       "../textures/skybox/top.jpg",
       "../textures/skybox/bottom.jpg",
       "../textures/skybox/front.jpg",
       "../textures/skybox/back.jpg"
   };

   m_iCubemapTexture = loadCubemap(faces);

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
        m_fDeltaTime = m_fCurrentFrame - m_fLastFrame;
        //Change the last frame to the current one for new calculations
        m_fLastFrame = m_fCurrentFrame;

        //Check input
        glfwPollEvents();

        //Close program with ESC
        if (glfwGetKey(pGLFWWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) Finalize();

        //Background color
        //glClearColor(0.75f, 0.0f, 1.0f, 1.0f);

        //Clear
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // --- Skybox / Sky Sphere zeichnen ---
        if (m_pSkyBoxShader != nullptr && m_pSkybox != nullptr)
        {
            glDepthMask(GL_FALSE); // verhindert, dass Sky Depth schreibt
            glDepthFunc(GL_LEQUAL);
            m_pSkyBoxShader->Run();

            glm::mat4 view = glm::mat4(glm::mat3(m_pCamera->GetViewMatrix())); // Translation entfernen
            glm::mat4 projection = glm::perspective(
                glm::radians(m_pCamera->GetFOV()),
                (float)m_iScreenWidth / (float)m_iScreenHeight,
                0.1f,
                100.0f
            );

            glUniformMatrix4fv(glGetUniformLocation(m_pSkyBoxShader->GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(glGetUniformLocation(m_pSkyBoxShader->GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

            // Cubemap Texture binden
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_CUBE_MAP, m_iCubemapTexture);
            glUniform1i(glGetUniformLocation(m_pSkyBoxShader->GetProgramID(), "skybox"), 0);
            
            m_pSkybox->Run();
            glDepthFunc(GL_LESS);  
            glDepthMask(GL_TRUE);

        }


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
            glUniform3f(m_iObjectColor, 1, 1, 1);
        }

        if (m_pCamera != nullptr) m_pCamera->Run(m_fDeltaTime);

        if (m_pTransform != nullptr) m_pTransform->Run(*m_pShader, *m_pCamera);


        //Draw Mesh
        if (m_pMesh != nullptr) m_pMesh->Run();
        glUseProgram(m_pShader->GetProgramID());

        // Lichtparameter
        glUniform3fv(glGetUniformLocation(m_pShader->GetProgramID(), "lightPos"), 1, glm::value_ptr(m_lightPos));
        glUniform3fv(glGetUniformLocation(m_pShader->GetProgramID(), "viewPos"), 1, glm::value_ptr(m_pCamera->GetPosition()));
        glUniform3f(glGetUniformLocation(m_pShader->GetProgramID(), "lightColor"), 1.0f, 1.0f, 1.0f);


        // Matrizen
        glm::mat4 model = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(m_pShader->GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(model));
        glm::mat4 view = m_pCamera->GetViewMatrix();
        glUniformMatrix4fv(glGetUniformLocation(m_pShader->GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));
        glm::mat4 projection = glm::perspective(glm::radians(m_pCamera->GetFOV()), (float)m_iScreenWidth / m_iScreenHeight, 0.1f, 100.0f);
        glUniformMatrix4fv(glGetUniformLocation(m_pShader->GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));


        if (m_pLightShader != nullptr && m_pLightCube != nullptr)
        {
            m_pLightShader->Run();
            m_pLightCube->RunLightCube();

            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, m_lightPos);
            model = glm::scale(model, glm::vec3(0.2f)); // kleiner Würfel

            glm::mat4 view = m_pCamera->GetViewMatrix();
            glm::mat4 projection = glm::perspective(glm::radians(m_pCamera->GetFOV()),
                (float)m_iScreenWidth / m_iScreenHeight,
                0.1f, 100.0f);

            glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(model));
            glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

            m_pLightCube->Run();
        }


        //Background drawing (no buffering)
        glfwSwapBuffers(pGLFWWindow);
    }

    if (m_pCamera != nullptr)
    {
        delete m_pCamera;
        m_pCamera = nullptr;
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

    if (m_pLightShader != nullptr)
    {
        delete m_pLightShader;
        m_pLightShader = nullptr;
    }

    if (m_pLightCube != nullptr)
    {
        delete m_pLightCube;
        m_pLightCube = nullptr;
    }

    if (m_pSkybox != nullptr)
    {
        m_pSkybox->Finalize();
        delete m_pSkybox;
        m_pSkybox = nullptr;
    }

    if (m_pSkyBoxShader != nullptr)
    {
        delete m_pSkyBoxShader;
        m_pSkyBoxShader = nullptr;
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

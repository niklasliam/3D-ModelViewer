#include "../Light.h"
#include "../ErrorHandler.h"

/// <summary>
/// Initiate the light source and light cube.
/// </summary>
void CLight::Initialize()
{
	//Light shader
	m_pLightShader = nullptr;
	if (m_pLightShader == nullptr) m_pLightShader = new CShader();
	if (m_pLightShader != nullptr) m_pLightShader->LoadFromFiles("../shaders/light.vert", "../shaders/light.frag");
	if (m_pLightShader != nullptr) m_pLightShader->Initialize();

	//Light cube mesh
	m_pLightCube = nullptr;
	if (m_pLightCube == nullptr) m_pLightCube = new CMesh();
	if (m_pLightCube != nullptr) m_pLightCube->CreateLightCube();

	//Initialize stats for the light position
	m_LightPos = glm::vec3(1.2f, 1.0f, 2.0f);
}

/// <summary>
/// Render light object and update light data.
/// </summary>
/// <param name="mainShader">Reference for active main shader</param>
/// <param name="camera">Camera reference to calculate view and projection matrix</param>
/// <param name="screenWidth">Reference for the width of the screen</param>
/// <param name="screenHeight">Reference for the height of the screen</param>
int32_t CLight::RenderAndUpdate(CShader& a_mainShader, CCamera& a_camera, int32_t a_screenWidth, int32_t a_screenHeight)
{
	//Activate main shader, that renders model
	glUseProgram(a_mainShader.GetProgramID());

	//Give light position to main shader
	glUniform3fv(glGetUniformLocation(a_mainShader.GetProgramID(), "lightPos"), 1, glm::value_ptr(m_LightPos));
	//Give view(camera) position to main shader
	glUniform3fv(glGetUniformLocation(a_mainShader.GetProgramID(), "viewPos"), 1, glm::value_ptr(a_camera.GetPosition()));
	//Give light color to main shader
	glUniform3f(glGetUniformLocation(a_mainShader.GetProgramID(), "lightColor"), 1.0f, 1.0f, 1.0f);

	//Initialize model matrix and pass it on to main shader
	glm::mat4 model = glm::mat4(1.0f);
	glUniformMatrix4fv(glGetUniformLocation(a_mainShader.GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(model));

	//Initialize view matrix and pass it on to main shader
	glm::mat4 view = a_camera.GetViewMatrix();
	glUniformMatrix4fv(glGetUniformLocation(a_mainShader.GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));

	//Initialize projection matrix and pass it on to main shader
	glm::mat4 projection = glm::perspective(glm::radians(a_camera.GetFieldOfView()),
		(float)a_screenWidth / a_screenHeight, 0.1f, 100.0f);
	glUniformMatrix4fv(glGetUniformLocation(a_mainShader.GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

	//Activate light shader
	if (m_pLightShader != nullptr) m_pLightShader->Activate();
	//Draw light cube
	if (m_pLightCube != nullptr) m_pLightCube->RenderAndConfigureLightCube();

	//Reset model
	model = glm::mat4(1.0f);
	//Shift model to postion of light source
	model = glm::translate(model, m_LightPos);
	//Scale model smaller
	model = glm::scale(model, glm::vec3(0.2f));

	//Get view and projection matrix of camera again
	view = a_camera.GetViewMatrix();
	projection = glm::perspective(glm::radians(a_camera.GetFieldOfView()),
		(float)a_screenWidth / a_screenHeight, 0.1f, 100.0f);

	//Uniforms will only be set, if light shader is valid
	if (m_pLightShader == nullptr)
	{
		CErrorHandler::ErrorMessage(30, "Light shader is invalid!");
		return -30;
	}
	if (m_pLightShader->GetProgramID() == 0)
	{
		CErrorHandler::ErrorMessage(31, "Couldn't compile light shader ID!");
		return -31;
	}

	//Pass on matrixes to light shader
	glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "model"), 1, GL_FALSE, glm::value_ptr(model));
	glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "view"), 1, GL_FALSE, glm::value_ptr(view));
	glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

	//Draw light cube with current light shader 
	if (m_pLightCube != nullptr) m_pLightCube->RenderAndConfigure();
	else
	{
		CErrorHandler::ErrorMessage(32, "Couldn't draw light cube with light shader");
		return -32;
	}


	return 0;
}

/// <summary>
/// Delete the created objects for light shader 
/// and light cube, to clean up.
/// </summary>
void CLight::Finalize()
{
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
}
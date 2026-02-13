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
	if (m_pLightShader != nullptr) m_pLightShader->LoadFromFiles(M_S_SHDRVRT_CMD, M_S_SHDRFRG_CMD);
	if (m_pLightShader != nullptr) m_pLightShader->Initialize();

	//Light cube mesh
	m_pLightCube = nullptr;
	if (m_pLightCube == nullptr) m_pLightCube = new CMesh();
	if (m_pLightCube != nullptr) m_pLightCube->CreateLightCube();

	//Initialize stats for the light position
	m_LightPos = glm::vec3(M_F_LIGHT_X_POSITION, M_F_LIGHT_Y_POSITION, M_F_LIGHT_Z_POSITION);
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
	glUniform3fv(glGetUniformLocation(a_mainShader.GetProgramID(), M_S_LGHTPOS_CMD),
	M_I_VALUE_ONE, glm::value_ptr(m_LightPos));

	//Give view(camera) position to main shader
	glUniform3fv(glGetUniformLocation(a_mainShader.GetProgramID(), M_S_VIEWPOS_CMD),
	M_I_VALUE_ONE, glm::value_ptr(a_camera.GetPosition()));

	//Give light color to main shader
	glUniform3f(glGetUniformLocation(a_mainShader.GetProgramID(), M_S_LGHTCLR_CMD),
	M_I_FLOAT_VALUE_ONE, M_I_FLOAT_VALUE_ONE, M_I_FLOAT_VALUE_ONE);

	//Initialize model matrix and pass it on to main shader
	glm::mat4 model = glm::mat4(M_I_FLOAT_VALUE_ONE);
	glUniformMatrix4fv(glGetUniformLocation(a_mainShader.GetProgramID(), M_S_MODEL_CMD),
	M_I_VALUE_ONE, GL_FALSE, glm::value_ptr(model));

	//Initialize view matrix and pass it on to main shader
	glm::mat4 view = a_camera.GetViewMatrix();
	glUniformMatrix4fv(glGetUniformLocation(a_mainShader.GetProgramID(), M_S_VIEW_CMD), 
	M_I_VALUE_ONE, GL_FALSE, glm::value_ptr(view));

	//Initialize projection matrix and pass it on to main shader
	glm::mat4 projection = glm::perspective(glm::radians(a_camera.GetFieldOfView()),
	(float)a_screenWidth / a_screenHeight, M_I_FLOAT_VALUE_ZERO_ONE, M_I_FLOAT_VALUE_HUNDRED);

	glUniformMatrix4fv(glGetUniformLocation(a_mainShader.GetProgramID(), M_S_PROJCT_CMD), 
	M_I_VALUE_ONE, GL_FALSE, glm::value_ptr(projection));

	//Activate light shader
	if (m_pLightShader != nullptr) m_pLightShader->Activate();
	//Draw light cube
	if (m_pLightCube != nullptr) m_pLightCube->RenderAndConfigureLightCube();

	//Reset model
	model = glm::mat4(M_I_FLOAT_VALUE_ONE);
	//Shift model to postion of light source
	model = glm::translate(model, m_LightPos);
	//Scale model smaller
	model = glm::scale(model, glm::vec3(M_I_FLOAT_VALUE_ZERO_TWO));

	//Get view and projection matrix of camera again
	view = a_camera.GetViewMatrix();
	projection = glm::perspective(glm::radians(a_camera.GetFieldOfView()),
		(float)a_screenWidth / a_screenHeight, M_I_FLOAT_VALUE_ZERO_ONE, M_I_FLOAT_VALUE_HUNDRED);

	//Uniforms will only be set, if light shader is valid
	if (m_pLightShader == nullptr)
	{
		CErrorHandler::ErrorMessage(M_I_MESSAGE_THIRTY, M_S_LGHTSHD_CMD);
		return -M_I_ERROR_THIRTY;
	}
	if (m_pLightShader->GetProgramID() == M_I_VALUE_ZERO)
	{
		CErrorHandler::ErrorMessage(M_I_MESSAGE_THIRTYONE, M_S_CMPLGHT_CMD);
		return M_I_ERROR_THIRTYONE;
	}

	//Pass on matrixes to light shader
	glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), M_S_MODEL_CMD), M_I_VALUE_ONE, 
	GL_FALSE, glm::value_ptr(model));

	glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), M_S_VIEW_CMD), M_I_VALUE_ONE, 
	GL_FALSE, glm::value_ptr(view));

	glUniformMatrix4fv(glGetUniformLocation(m_pLightShader->GetProgramID(), M_S_PROJCT_CMD), M_I_VALUE_ONE, 
	GL_FALSE, glm::value_ptr(projection));

	//Draw light cube with current light shader 
	if (m_pLightCube != nullptr) m_pLightCube->RenderAndConfigure();
	else
	{
		CErrorHandler::ErrorMessage(M_I_MESSAGE_THIRTYTWO, M_S_DRWLGHT_CMD);
		return M_I_ERROR_THIRTYTWO;
	}


	return M_I_VALUE_ZERO;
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
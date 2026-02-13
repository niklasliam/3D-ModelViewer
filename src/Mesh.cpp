#include "../Mesh.h"

/// <summary>
/// Initialize the positions, normals, colors and text coordinates
/// for the main object with the VAO and VBO.
/// </summary>
void CMesh::Initialize()
{
	//Vertex array object saves the layout
	glGenVertexArrays(M_I_VALUE_ONE, &m_iVAO);

	//Vertex buffer object saves the vertex data
	glGenBuffers(M_I_VALUE_ONE, &m_iVBO);

	//Vertex buffer elements for indices
	glGenBuffers(M_I_VALUE_ONE, &m_iEBO);

	//Activate the VAO
	glBindVertexArray(m_iVAO);

	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, m_iVBO);

	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fVertices.size() * sizeof(float), m_fVertices.data(), GL_STATIC_DRAW);


	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_iEBO);

	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_iIndices.size() * sizeof(uint32_t), m_iIndices.data(), GL_STATIC_DRAW);

	//Tell OpenGL how to interprete the 11 float values
	//Position 
	glVertexAttribPointer(M_I_VALUE_ZERO, M_I_VALUE_THREE, GL_FLOAT, GL_FALSE, 
	M_I_VALUE_ELEVEN * sizeof(float), (void*)M_I_VALUE_ZERO);
	glEnableVertexAttribArray(M_I_VALUE_ZERO);

	//Normal 
	glVertexAttribPointer(M_I_VALUE_ONE, M_I_VALUE_THREE, GL_FLOAT, GL_FALSE, 
	M_I_VALUE_ELEVEN * sizeof(float), (void*)(M_I_VALUE_THREE * sizeof(float)));
	glEnableVertexAttribArray(M_I_VALUE_ONE);

	//Color 
	glVertexAttribPointer(M_I_VALUE_TWO, M_I_VALUE_THREE, GL_FLOAT, GL_FALSE, 
	M_I_VALUE_ELEVEN * sizeof(float), (void*)(M_I_VALUE_SIX * sizeof(float)));
	glEnableVertexAttribArray(M_I_VALUE_TWO);

	//Texcoords 
	glVertexAttribPointer(M_I_VALUE_THREE, M_I_VALUE_TWO, GL_FLOAT, GL_FALSE, 
	M_I_VALUE_ELEVEN * sizeof(float), (void*)(M_I_VALUE_NINE * sizeof(float)));
	glEnableVertexAttribArray(M_I_VALUE_THREE);

	//Unbind
	glBindBuffer(GL_ARRAY_BUFFER, M_I_VALUE_ZERO);
	glBindVertexArray(M_I_VALUE_ZERO);
}

//Render the configured main object
void CMesh::RenderAndConfigure()
{
	//Activate VAO
	glBindVertexArray(m_iVAO);

	//Draw the triangles
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_iIndices.size()), GL_UNSIGNED_INT, DRAW_OFFSET_ZERO);

	//Deactivate VAO
	glBindVertexArray(M_I_VALUE_ZERO);
}

/// <summary>
/// Initialize the positions for the 
/// light cube with the VAO and VBO.
/// </summary>
void CMesh::CreateLightCube()
{
	//Vertex array object saves the layout
	glGenVertexArrays(M_I_VALUE_ONE, &m_iLightVAO);
	//Vertex buffer object saves the vertex data
	glGenBuffers(M_I_VALUE_ONE, &m_iLightVBO);

	glGenBuffers(M_I_VALUE_ONE, &m_iLightEBO);

	//Activate the VAO
	glBindVertexArray(m_iLightVAO);
	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, m_iLightVBO);
	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fLightVertices.size() * sizeof(float),
	m_fLightVertices.data(), GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_iLightEBO);

	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_iLightIndices.size() * sizeof(uint32_t),
	m_iLightIndices.data(), GL_STATIC_DRAW);
	// Position
	glVertexAttribPointer(M_I_VALUE_ZERO, M_I_VALUE_THREE, GL_FLOAT, GL_FALSE,
	M_I_VALUE_THREE * sizeof(float), (void*)M_I_VALUE_ZERO);
	glEnableVertexAttribArray(M_I_VALUE_ZERO);

	//Unbind
	glBindVertexArray(M_I_VALUE_ZERO);
}

/// <summary>
/// To render the light cube.
/// </summary>
void CMesh::RenderAndConfigureLightCube()
{
	//Activate light cube VAO
	glBindVertexArray(m_iLightVAO);
	//Draw the 36 vertices
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_iLightIndices.size()), GL_UNSIGNED_INT, DRAW_OFFSET_ZERO);
	//Unbind
	glBindVertexArray(M_I_VALUE_ZERO);
}

/// <summary>
/// Delete all GPU objects.
/// </summary>
void CMesh::Finalize()
{
	glDeleteVertexArrays(M_I_VALUE_ONE, &m_iVAO);
	glDeleteBuffers(M_I_VALUE_ONE, &m_iVBO);
	glDeleteBuffers(M_I_VALUE_ONE, &m_iEBO);
	glDeleteVertexArrays(M_I_VALUE_ONE, &m_iLightVAO);
	glDeleteBuffers(M_I_VALUE_ONE, &m_iLightVBO);
	glDeleteBuffers(M_I_VALUE_ONE, &m_iLightEBO);
}

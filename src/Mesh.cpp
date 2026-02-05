#include "../Mesh.h"

/// <summary>
/// Initialize the positions, normals, colors and text coordinates
/// for the main object with the VAO and VBO.
/// </summary>
void CMesh::Initialize()
{
	//Every vertex consists of 11 floats
	m_fVertices = 
	{
		//Back 
		-0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f,

		//Front 
		-0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 0.0f, 1.0f,   0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   0.0f, 1.0f, 1.0f,   1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,   1.0f, 1.0f, 1.0f,   0.0f, 1.0f,

		//Left 
		-0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.0f, 1.0f, 1.0f,   0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,   0.5f, 1.0f, 1.0f,   1.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 0.5f, 1.0f,   1.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,   1.0f, 0.0f, 1.0f,   0.0f, 1.0f,

		//Right 
		 0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.5f, 0.0f,   0.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.5f, 0.5f,   1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 1.0f, 0.5f,   1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,   1.0f, 0.0f, 0.5f,   0.0f, 1.0f,

		 //Bottom
		 -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   0.5f, 0.5f, 0.5f,   0.0f, 0.0f,
		  0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,   0.5f, 0.5f, 1.0f,   1.0f, 0.0f,
		  0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 0.5f, 1.0f,   1.0f, 1.0f,
		 -0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,   1.0f, 0.5f, 0.5f,   0.0f, 1.0f,

		 //Top 
		 -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   0.5f, 1.0f, 0.5f,   0.0f, 0.0f,
		  0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 1.0f, 0.5f,   1.0f, 0.0f,
		  0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   1.0f, 1.0f, 1.0f,   1.0f, 1.0f,
		 -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,   0.5f, 1.0f, 1.0f,   0.0f, 1.0f
	};

	//The indices
	m_iIndices =
	{
		//Back
		0, 1, 2, 2, 3, 0,       
		//Front
		4, 5, 6, 6, 7, 4, 
		//Left
		8, 9,10,10,11, 8,  
		//Right
	   12,13,14,14,15,12,       
	   //Bottom
	   16,17,18,18,19,16,     
	   //Top
	   20,21,22,22,23,20        
	};

	//Vertex array object saves the layout
	glGenVertexArrays(1, &m_iVAO);

	//Vertex buffer object saves the vertex data
	glGenBuffers(1, &m_iVBO);

	//Vertex buffer elements for indices
	glGenBuffers(1, &m_iEBO);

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
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Normal 
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	//Color 
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	//Texcoords 
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	//Unbind
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

//Render the configured main object
void CMesh::RenderAndConfigure()
{
	//Activate VAO
	glBindVertexArray(m_iVAO);

	//Draw the triangles
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_iIndices.size()), GL_UNSIGNED_INT, 0);

	//Deactivate VAO
	glBindVertexArray(0);
}

/// <summary>
/// Initialize the positions for the 
/// light cube with the VAO and VBO.
/// </summary>
void CMesh::CreateLightCube()
{
	m_fLightVertices = 
	{
	-0.5f, -0.5f, -0.5f, 
	 0.5f, -0.5f, -0.5f, 
	 0.5f,  0.5f, -0.5f, 
	-0.5f,  0.5f, -0.5f, 
	-0.5f, -0.5f,  0.5f,
	 0.5f, -0.5f,  0.5f, 
	 0.5f,  0.5f,  0.5f, 
	-0.5f,  0.5f,  0.5f  
	};

	m_iLightIndices = 
	{
		//Back
		0,1,2,2,3,0,
		//Front
		4,5,6,6,7,4,  
		//Left
		0,4,7,7,3,0,  
		//Right
		1,5,6,6,2,1,  
		//Bottom
		0,1,5,5,4,0,  
		//Top
		3,2,6,6,7,3  
	};

	//Vertex array object saves the layout
	glGenVertexArrays(1, &m_iLightVAO);
	//Vertex buffer object saves the vertex data
	glGenBuffers(1, &m_iLightVBO);

	glGenBuffers(1, &m_iLightEBO);

	//Activate the VAO
	glBindVertexArray(m_iLightVAO);
	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, m_iLightVBO);
	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fLightVertices.size() * sizeof(float), m_fLightVertices.data(), GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_iLightEBO);

	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_iLightIndices.size() * sizeof(uint32_t), m_iLightIndices.data(), GL_STATIC_DRAW);
	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Unbind
	glBindVertexArray(0);
}

/// <summary>
/// To render the light cube.
/// </summary>
void CMesh::RenderAndConfigureLightCube()
{
	//Activate light cube VAO
	glBindVertexArray(m_iLightVAO);
	//Draw the 36 vertices
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_iLightIndices.size()), GL_UNSIGNED_INT, 0);
	//Unbind
	glBindVertexArray(0);
}

/// <summary>
/// Delete all GPU objects.
/// </summary>
void CMesh::Finalize()
{
	glDeleteVertexArrays(1, &m_iVAO);
	glDeleteBuffers(1, &m_iVBO);
	glDeleteBuffers(1, &m_iEBO);
	glDeleteVertexArrays(1, &m_iLightVAO);
	glDeleteBuffers(1, &m_iLightVBO);
	glDeleteBuffers(1, &m_iLightEBO);
}

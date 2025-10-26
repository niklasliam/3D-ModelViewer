#include "../Mesh.h"

/// <summary>
/// Initialize the positions, normals, colors and text coordinates
/// for the main object with the VAO and VBO.
/// </summary>
void CMesh::Initialize()
{
	//Every vertex consists of 11 floats
	m_fVertices = {
		//Positions           //Normals           //Colors         //Texcoords
		//Front face
		-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,1.0f,0.0f,  1.0f,0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f,1.0f,0.0f,  0.0f,1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,

		//Back face
		-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f,1.0f,0.0f,  1.0f,0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f,1.0f,0.0f,  0.0f,1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,

		//Left face
		-0.5f,  0.5f,  0.5f, -1.0f,0.0f,0.0f,  1.0f,1.0f,0.0f,  1.0f,0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,0.0f,0.0f,  0.0f,1.0f,1.0f,  1.0f,1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,0.0f,0.0f,  1.0f,0.0f,1.0f,  0.0f,1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,0.0f,0.0f,  1.0f,0.0f,1.0f,  0.0f,1.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,0.0f,0.0f,  1.0f,0.5f,0.2f,  0.0f,0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,0.0f,0.0f,  1.0f,0.5f,0.2f,  1.0f,0.0f,

		//Right face
		 0.5f,  0.5f,  0.5f, 1.0f,0.0f,0.0f,  0.2f,0.5f,1.0f,  1.0f,0.0f,
		 0.5f,  0.5f, -0.5f, 1.0f,0.0f,0.0f,  0.8f,0.3f,1.0f,  1.0f,1.0f,
		 0.5f, -0.5f, -0.5f, 1.0f,0.0f,0.0f,  0.6f,0.4f,0.7f,  0.0f,1.0f,
		 0.5f, -0.5f, -0.5f, 1.0f,0.0f,0.0f,  0.6f,0.4f,0.7f,  0.0f,1.0f,
		 0.5f, -0.5f,  0.5f, 1.0f,0.0f,0.0f,  0.3f,0.2f,1.0f,  0.0f,0.0f,
		 0.5f,  0.5f,  0.5f, 1.0f,0.0f,0.0f,  0.3f,0.2f,1.0f,  1.0f,0.0f,

		 //Bottom face
		 -0.5f, -0.5f, -0.5f, 0.0f,-1.0f,0.0f,  0.5f,0.1f,0.7f,  0.0f,1.0f,
		  0.5f, -0.5f, -0.5f, 0.0f,-1.0f,0.0f,  0.7f,0.3f,0.5f,  1.0f,1.0f,
		  0.5f, -0.5f,  0.5f, 0.0f,-1.0f,0.0f,  0.8f,0.4f,0.3f,  1.0f,0.0f,
		  0.5f, -0.5f,  0.5f, 0.0f,-1.0f,0.0f,  0.8f,0.4f,0.3f,  1.0f,0.0f,
		 -0.5f, -0.5f,  0.5f, 0.0f,-1.0f,0.0f,  0.3f,0.7f,0.6f,  0.0f,0.0f,
		 -0.5f, -0.5f, -0.5f, 0.0f,-1.0f,0.0f,  0.3f,0.7f,0.6f,  0.0f,1.0f,

		 //Top face
		 -0.5f,  0.5f, -0.5f, 0.0f,1.0f,0.0f,  0.1f,1.0f,0.3f,  0.0f,1.0f,
		  0.5f,  0.5f, -0.5f, 0.0f,1.0f,0.0f,  0.2f,0.8f,0.4f,  1.0f,1.0f,
		  0.5f,  0.5f,  0.5f, 0.0f,1.0f,0.0f,  0.4f,0.6f,0.9f,  1.0f,0.0f,
		  0.5f,  0.5f,  0.5f, 0.0f,1.0f,0.0f,  0.4f,0.6f,0.9f,  1.0f,0.0f,
		 -0.5f,  0.5f,  0.5f, 0.0f,1.0f,0.0f,  0.9f,0.3f,0.8f,  0.0f,0.0f,
		 -0.5f,  0.5f, -0.5f, 0.0f,1.0f,0.0f,  0.9f,0.3f,0.8f,  0.0f,1.0f
	};


	//Vertex array object saves the layout
	glGenVertexArrays(1, &m_iVAO);

	//Vertex buffer object saves the vertex data
	glGenBuffers(1, &m_iVBO);

	//Activate the VAO
	glBindVertexArray(m_iVAO);

	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, m_iVBO);

	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fVertices.size() * sizeof(float), m_fVertices.data(), GL_STATIC_DRAW);


	//Tell OpenGL how to interprete the 8 float values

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
void CMesh::Run()
{
	//Activate VAO
	glBindVertexArray(m_iVAO);

	//Draw the triangles
	glDrawArrays(GL_TRIANGLES, 0, 36);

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
		//Position
		-0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,
		-0.5f,  0.5f, -0.5f,
		-0.5f, -0.5f, -0.5f,

		-0.5f, -0.5f,  0.5f,
		 0.5f, -0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,
		-0.5f, -0.5f,  0.5f,

		-0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f, -0.5f,
		-0.5f, -0.5f, -0.5f,
		-0.5f, -0.5f, -0.5f,
		-0.5f, -0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,

		 0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,

		-0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f, -0.5f,
		 0.5f, -0.5f,  0.5f,
		 0.5f, -0.5f,  0.5f,
		-0.5f, -0.5f,  0.5f,
		-0.5f, -0.5f, -0.5f,

		-0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f, -0.5f,
		 0.5f,  0.5f,  0.5f,
		 0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f,  0.5f,
		-0.5f,  0.5f, -0.5f
	};

	//Vertex array object saves the layout
	glGenVertexArrays(1, &m_iLightVAO);
	//Vertex buffer object saves the vertex data
	glGenBuffers(1, &m_iLightVBO);

	//Activate the VAO
	glBindVertexArray(m_iLightVAO);
	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, m_iLightVBO);
	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fLightVertices.size() * sizeof(float), m_fLightVertices.data(), GL_STATIC_DRAW);

	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Unbind
	glBindVertexArray(0);
}

/// <summary>
/// To render the light cube.
/// </summary>
void CMesh::RunLightCube()
{
	//Activate light cube VAO
	glBindVertexArray(m_iLightVAO);
	//Draw the 36 vertices
	glDrawArrays(GL_TRIANGLES, 0, 36);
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
	glDeleteVertexArrays(1, &m_iLightVAO);
	glDeleteBuffers(1, &m_iLightVBO);
}

#include "../Mesh.h"

void CMesh::Initialize()
{
	//Every vertex consists of 8 floats
	m_fVertices = {
		// positions          // colors           // texture coords
		-0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,

		-0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,

		-0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f,  1.0f, 1.0f,
		-0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  1.0f, 0.5f, 0.2f,  0.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,  1.0f, 0.5f, 0.2f,  1.0f, 0.0f,

		 0.5f,  0.5f,  0.5f,  0.2f, 0.5f, 1.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  0.8f, 0.3f, 1.0f,  1.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  0.6f, 0.4f, 0.7f,  0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  0.6f, 0.4f, 0.7f,  0.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  0.3f, 0.2f, 1.0f,  0.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.3f, 0.2f, 1.0f,  1.0f, 0.0f,

		-0.5f, -0.5f, -0.5f,  0.5f, 0.1f, 0.7f,  0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  0.7f, 0.3f, 0.5f,  1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  0.8f, 0.4f, 0.3f,  1.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.8f, 0.4f, 0.3f,  1.0f, 0.0f,
		-0.5f, -0.5f,  0.5f,  0.3f, 0.7f, 0.6f,  0.0f, 0.0f,
		-0.5f, -0.5f, -0.5f,  0.3f, 0.7f, 0.6f,  0.0f, 1.0f,

		-0.5f,  0.5f, -0.5f,  0.1f, 1.0f, 0.3f,  0.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,  0.2f, 0.8f, 0.4f,  1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.4f, 0.6f, 0.9f,  1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.4f, 0.6f, 0.9f,  1.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,  0.9f, 0.3f, 0.8f,  0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,  0.9f, 0.3f, 0.8f,  0.0f, 1.0f
	};



	//Vertex array object saves the layout
	glGenVertexArrays(1, &VAO);

	//Vertex buffer object saves the vertex data
	glGenBuffers(1, &VBO);

	//Activate the VAO
	glBindVertexArray(VAO);

	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fVertices.size() * sizeof(float), m_fVertices.data(), GL_STATIC_DRAW);

	//Upload the indice data from RAM to GPU
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_iIndices.size() * sizeof(unsigned int), m_iIndices.data(), GL_STATIC_DRAW);

	//Tell OpenGL how to interprete the 8 float values
	//Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	//Color
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	//Textcoordinates
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	//Unbind
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void CMesh::Run()
{
	//Activate VAO
	glBindVertexArray(VAO);

	//Draw the triangles
	glDrawArrays(GL_TRIANGLES, 0, 36);

	//Deactivate VAO
	glBindVertexArray(0);
}

void CMesh::CreateLightCube() 
{
	float m_fLightVertices[] = 
	{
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

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(m_fLightVertices), m_fLightVertices, GL_STATIC_DRAW);

	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);
}

void CMesh::Finalize()
{
	//Delete all GPU objects
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

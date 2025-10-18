#include "../Mesh.h"

void CMesh::Initialize()
{
	//Every vertex consists of 11 floats
	m_fVertices = {
		// positions          // normals         // colors           // texcoords
		// Front face
		-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,1.0f,0.0f,  1.0f,0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f,1.0f,0.0f,  0.0f,1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,

		// Back face
		-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f,1.0f,0.0f,  1.0f,0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f,0.0f,1.0f,  1.0f,1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f,1.0f,0.0f,  0.0f,1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f,0.0f,0.0f,  0.0f,0.0f,

		// Left face
		-0.5f,  0.5f,  0.5f, -1.0f,0.0f,0.0f,  1.0f,1.0f,0.0f,  1.0f,0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,0.0f,0.0f,  0.0f,1.0f,1.0f,  1.0f,1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,0.0f,0.0f,  1.0f,0.0f,1.0f,  0.0f,1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,0.0f,0.0f,  1.0f,0.0f,1.0f,  0.0f,1.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,0.0f,0.0f,  1.0f,0.5f,0.2f,  0.0f,0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,0.0f,0.0f,  1.0f,0.5f,0.2f,  1.0f,0.0f,

		// Right face
		 0.5f,  0.5f,  0.5f, 1.0f,0.0f,0.0f,  0.2f,0.5f,1.0f,  1.0f,0.0f,
		 0.5f,  0.5f, -0.5f, 1.0f,0.0f,0.0f,  0.8f,0.3f,1.0f,  1.0f,1.0f,
		 0.5f, -0.5f, -0.5f, 1.0f,0.0f,0.0f,  0.6f,0.4f,0.7f,  0.0f,1.0f,
		 0.5f, -0.5f, -0.5f, 1.0f,0.0f,0.0f,  0.6f,0.4f,0.7f,  0.0f,1.0f,
		 0.5f, -0.5f,  0.5f, 1.0f,0.0f,0.0f,  0.3f,0.2f,1.0f,  0.0f,0.0f,
		 0.5f,  0.5f,  0.5f, 1.0f,0.0f,0.0f,  0.3f,0.2f,1.0f,  1.0f,0.0f,

		 // Bottom face
		 -0.5f, -0.5f, -0.5f, 0.0f,-1.0f,0.0f,  0.5f,0.1f,0.7f,  0.0f,1.0f,
		  0.5f, -0.5f, -0.5f, 0.0f,-1.0f,0.0f,  0.7f,0.3f,0.5f,  1.0f,1.0f,
		  0.5f, -0.5f,  0.5f, 0.0f,-1.0f,0.0f,  0.8f,0.4f,0.3f,  1.0f,0.0f,
		  0.5f, -0.5f,  0.5f, 0.0f,-1.0f,0.0f,  0.8f,0.4f,0.3f,  1.0f,0.0f,
		 -0.5f, -0.5f,  0.5f, 0.0f,-1.0f,0.0f,  0.3f,0.7f,0.6f,  0.0f,0.0f,
		 -0.5f, -0.5f, -0.5f, 0.0f,-1.0f,0.0f,  0.3f,0.7f,0.6f,  0.0f,1.0f,

		 // Top face
		 -0.5f,  0.5f, -0.5f, 0.0f,1.0f,0.0f,  0.1f,1.0f,0.3f,  0.0f,1.0f,
		  0.5f,  0.5f, -0.5f, 0.0f,1.0f,0.0f,  0.2f,0.8f,0.4f,  1.0f,1.0f,
		  0.5f,  0.5f,  0.5f, 0.0f,1.0f,0.0f,  0.4f,0.6f,0.9f,  1.0f,0.0f,
		  0.5f,  0.5f,  0.5f, 0.0f,1.0f,0.0f,  0.4f,0.6f,0.9f,  1.0f,0.0f,
		 -0.5f,  0.5f,  0.5f, 0.0f,1.0f,0.0f,  0.9f,0.3f,0.8f,  0.0f,0.0f,
		 -0.5f,  0.5f, -0.5f, 0.0f,1.0f,0.0f,  0.9f,0.3f,0.8f,  0.0f,1.0f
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
	//glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_iIndices.size() * sizeof(unsigned int), m_iIndices.data(), GL_STATIC_DRAW);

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

	glGenVertexArrays(1, &lightVAO);
	glGenBuffers(1, &lightVBO);

	glBindVertexArray(lightVAO);
	glBindBuffer(GL_ARRAY_BUFFER, lightVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(m_fLightVertices), m_fLightVertices, GL_STATIC_DRAW);

	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);
}

void CMesh::RunLightCube()
{
	glBindVertexArray(lightVAO);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);
}

void CMesh::Finalize()
{
	//Delete all GPU objects
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &lightVAO);
	glDeleteBuffers(1, &lightVBO);
}

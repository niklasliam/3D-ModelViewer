#include "../Mesh.h"

void CMesh::Initialize()
{
	//Every vertex consists of 8 floats
	m_fVertices =
	{
	//Positions          //Colors           //Texture coordinates
	 0.5f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f, //Top right
	 0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f, //Bottom right
	-0.5f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, //Bottom left
	-0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 0.0f,  0.0f, 1.0f  //Top left

	};

	//2 Triangles = Rectangle
	m_iIndices =
	{
		0, 1, 3,   //First triangle
		1, 2, 3    //Second triangle
	};

	//Vertex array object saves the layout
	glGenVertexArrays(1, &VAO);

	//Vertex buffer object saves the vertex data
	glGenBuffers(1, &VBO);

	//Element buffer object saves the indices for triangles
	glGenBuffers(1, &EBO);

	//Activate the VAO
	glBindVertexArray(VAO);

	//Bind the VBO data 
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//Upload the vertex data from RAM to GPU
	glBufferData(GL_ARRAY_BUFFER, m_fVertices.size() * sizeof(float), m_fVertices.data(), GL_STATIC_DRAW);

	//Bind the EBO data 
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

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
	glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_iIndices.size()), GL_UNSIGNED_INT, 0);

	//Deactivate VAO
	glBindVertexArray(0);
}

void CMesh::Finalize()
{
	//Delete all GPU objects
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

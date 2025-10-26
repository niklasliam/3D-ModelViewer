#version 450 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 3) in vec2 aTexCoord; 

//Fragment position
out vec3 FragPos;
//Normal vector
out vec3 Normal;
//Texture coordinates
out vec2 TexCoords; 

//For transformation into world space
uniform mat4 model;
//For transformation from world space into view(camera)space
uniform mat4 view;
//For projecting 3D space to the monitor
uniform mat4 projection;

void main()
{
    //Transform the local position into world position
    FragPos = vec3(model * vec4(aPos, 1.0));
    //Calculate the normal into the world space 
    Normal = mat3(transpose(inverse(model))) * aNormal;
    //Pass on unchanged texture coordinates
    TexCoords = aTexCoord; 
    //Calculate the monitor position of the vertex
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}

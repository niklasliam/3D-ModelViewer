#version 450 core
//Vertex position for the skybox cube
layout (location = 0) in vec3 aPos;

//The texture coordinates
out vec3 TexCoords;

//For transformation from world space into view(camera)space
uniform mat4 view;
//For projecting 3D space to the monitor
uniform mat4 projection;

void main()
{
    //Calculate Vertex position into clip space
    vec4 pos = projection * view * vec4(aPos, 1.0);
    //Set skybox always to be in background
    gl_Position = pos.xyww; 
    //Pass on prior vertex directions to the fragment shader for texture coordinates
    TexCoords = aPos;
}
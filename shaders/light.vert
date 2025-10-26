#version 450 core
//For every vertext the 3D position
layout (location = 0) in vec3 aPos;

//For transformation into world space
uniform mat4 model;
//For transformation from world space into view(camera)space
uniform mat4 view;
//For projecting 3D space to the monitor
uniform mat4 projection;

void main()
{
    //Calculate the monitor position of the vertex
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
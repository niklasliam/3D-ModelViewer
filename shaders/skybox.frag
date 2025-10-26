#version 450 core
//Fragment colors
out vec4 FragColor;
//Texture coordinates
in vec3 TexCoords;

//Cubemap texture for skybox consisting of 6 images
uniform samplerCube skybox;

void main()
{
    //Gets the color out of the cubemap in texture coordinate dirction
    FragColor = texture(skybox, TexCoords);
}
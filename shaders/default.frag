#version 450 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D texture_diffuse;
uniform vec3 objectColor;

void main()
{
    vec4 texColor = texture(texture_diffuse, TexCoord);
    FragColor = texColor * vec4(objectColor, 1.0);
}

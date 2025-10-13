#version 450 core
in vec3 ourColor;
in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D ourTexture1;
uniform sampler2D ourTexture2;

void main()
{
    //FragColor = mix(texture(ourTexture1, TexCoord), texture(ourTexture2, TexCoord), 0.7) * vec4(ourColor, 1.0);

FragColor = mix(texture(ourTexture1, TexCoord), texture(ourTexture2, TexCoord), 0.5);
}

#version 450 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords; // NEU

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec3 lightColor;
uniform vec3 objectColor;

uniform sampler2D ourTexture1; // NEU: Textur 1
uniform sampler2D ourTexture2; // NEU: Textur 2 (optional)

// Mische Texturen mit Lichtberechnung
void main()
{
    // === Lichtberechnung wie bisher ===
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightColor;

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    float specularStrength = 0.5;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 lighting = (ambient + diffuse + specular) * objectColor;

    // === Textur-Sampling ===
    vec4 texColor1 = texture(ourTexture1, TexCoords);
    vec4 texColor2 = texture(ourTexture2, TexCoords);

    // einfache Mischung (z. B. 80 % erste Textur, 20 % zweite)
    vec4 mixedTex = mix(texColor1, texColor2, 0.2);

    FragColor = vec4(lighting, 1.0) * mixedTex;
}
#version 450 core
out vec4 FragColor;

//Fragment position
in vec3 FragPos;
//Normal vector
in vec3 Normal;
//Texture coordinate
in vec2 TexCoords; 

//Light source position
uniform vec3 lightPos;
//Position of viwer(camera)
uniform vec3 viewPos;
//Color for the light source 
uniform vec3 lightColor;
//Color for main object
uniform vec3 objectColor;

//Textures for main object
uniform sampler2D ourTexture1; 
uniform sampler2D ourTexture2; 

void main()
{
    //The light color is multiplied with the light strength
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightColor;

    //Normalize the normal vector interpolation
    vec3 norm = normalize(Normal);
    //Light direction for diffuse
    vec3 lightDir = normalize(lightPos - FragPos);
    //Scalar product between normal and the light direction
    float diff = max(dot(norm, lightDir), 0.0);
    //Diffuse color
    vec3 diffuse = diff * lightColor;

    //The more specular, the more shiney
    float specularStrength = 0.5;
    //Direction from fragment to the viewer camera
    vec3 viewDir = normalize(viewPos - FragPos);
    //Calculation for the reflection Direction
    vec3 reflectDir = reflect(-lightDir, norm);
    //Calculation for the specular 
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    //Specular color scales with strength and light color 
    vec3 specular = specularStrength * spec * lightColor;
    //The lighting product
    vec3 lighting = (ambient + diffuse + specular) * objectColor;

    //Texture 1 and 2 
    vec4 texColor1 = texture(ourTexture1, TexCoords);
    vec4 texColor2 = texture(ourTexture2, TexCoords);

    //Mix both textures together (first texture gets 80%, the second one only 20%)
    vec4 mixedTex = mix(texColor1, texColor2, 0.2);

    //The end result for the fragment color
    FragColor = vec4(lighting, 1.0) * mixedTex;
}
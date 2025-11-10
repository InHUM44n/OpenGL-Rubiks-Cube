#version 330 core

in vec2 vUV;
in vec3 vNormal;
in vec3 vFragPos; 

out vec4 FragColor;

uniform sampler2D uTex;
uniform vec3 uLightPos;
uniform vec3 uViewPos;
uniform vec3 uLightColor;
uniform vec3 uObjectColor;

void main()
{
    // Normalize the interpolated normal
    vec3 norm = normalize(vNormal);

    // Light direction
    vec3 lightDir = normalize(uLightPos - vFragPos);

    // View direction
    vec3 viewDir = normalize(uViewPos - vFragPos);

    // Halfway vector (Blinn-Phong)
    vec3 halfwayDir = normalize(lightDir + viewDir);

    // Ambient term
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * uLightColor;

    // Diffuse term
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * uLightColor;

    // Specular term
    float specularStrength = 0.5;
    float shininess = 32.0;
    float spec = pow(max(dot(norm, halfwayDir), 0.0), shininess);
    vec3 specular = specularStrength * spec * uLightColor;

    // Combine results
    vec3 lighting = (ambient + diffuse + specular) * uObjectColor;

    // Apply texture
    vec3 texColor = texture(uTex, vUV).rgb;

    FragColor = vec4(texColor * lighting, 1.0);
}
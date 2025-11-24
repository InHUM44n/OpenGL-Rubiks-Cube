#version 330 core

in vec2 vUV;
in vec3 vNormal;
in vec3 vFragPos;

out vec4 FragColor;

uniform sampler2D uTex;

void main()
{
    // Apply texture
    vec4 tex=texture(uTex,vUV);
    
    FragColor=vec4(tex.rgb,tex.a);
}
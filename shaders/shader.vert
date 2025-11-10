#version 330 core

// Position + UV Attributes
layout(location=0)in vec3 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec3 aNormal;

// Send to frag shader
out vec2 vUV;
out vec3 vNormal;
out vec3 vFragPos; 

// Model View Projection Matrix
uniform mat4 uMVP;
uniform mat4 uModel;
uniform mat4 uNormalMatrix;

void main()
{
    vUV = aUV;
    vFragPos = vec3(uModel * vec4(aPos, 1.0));
    vNormal = mat3(uNormalMatrix) * aNormal;
    gl_Position= uMVP * vec4(aPos, 1.0);
}

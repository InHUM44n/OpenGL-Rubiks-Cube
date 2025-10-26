#version 330 core

// Position + UV Attributes
layout(location=0)in vec3 aPos;
layout(location = 1) in vec2 aUV;

// Send to frag shader
out vec2 vUV;

// Model View Projection Matrix
uniform mat4 uMVP;

void main()
{
    vUV = aUV;
    gl_Position= uMVP * vec4(aPos.x, aPos.y, aPos.z, 1.0);
}

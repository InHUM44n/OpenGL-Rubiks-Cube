#include "rubiks_cube_part.h"

RubiksCubePart::RubiksCubePart(const float& size, const unsigned int& shader)
{
    this->shader = shader;
    float texelSize = 0.125f;
    // TODO: find out why the texels are always offset by 1
    float currentTexelOffset = -0.125f;

    // helper function to add a single vertex
    auto pushVertex = [&](const glm::vec3& position, const glm::vec2& uv, const glm::vec3& vertexNormal)
    {
        triangleCoordinates.push_back(position.x);
        triangleCoordinates.push_back(position.y);
        triangleCoordinates.push_back(position.z);
        triangleCoordinates.push_back(uv.x);
        triangleCoordinates.push_back(uv.y);
        triangleCoordinates.push_back(vertexNormal.x);
        triangleCoordinates.push_back(vertexNormal.y);
        triangleCoordinates.push_back(vertexNormal.z);
    };
    // Up (Z+)
    glm::vec3 surface1Normal = glm::vec3(.0f, .0f, 1.0f);
    pushVertex(glm::vec3(size, size, size), glm::vec2(currentTexelOffset, 0.0f), surface1Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize), surface1Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface1Normal);

    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset + texelSize, texelSize), surface1Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize), surface1Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface1Normal);

    currentTexelOffset += texelSize;

    // Right (Y+)
    glm::vec3 surface2Normal = glm::vec3(.0f, 1.0f, .0f);
    pushVertex(glm::vec3(size, size, size), glm::vec2(currentTexelOffset, 0.0f), surface2Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize), surface2Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface2Normal);
    
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize), surface2Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, texelSize), surface2Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface2Normal);

    currentTexelOffset += texelSize;

    // Front (X+)
    glm::vec3 surface3Normal = glm::vec3(1.0f, .0f, .0f);
    pushVertex(glm::vec3(size, size, size), glm::vec2(currentTexelOffset, 0.0f), surface3Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset, texelSize), surface3Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface3Normal);
    
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize), surface3Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset, texelSize), surface3Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface3Normal);

    currentTexelOffset += texelSize;

    // Down (Z-)
    glm::vec3 surface4Normal = glm::vec3(.0f, .0f, -1.0f);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(currentTexelOffset, 0.0f), surface4Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset, texelSize), surface4Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface4Normal);

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize), surface4Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset, texelSize), surface4Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface4Normal);

    currentTexelOffset += texelSize;

    // Left (Y-)
    glm::vec3 surface5Normal = glm::vec3(.0f, -1.0f, .0f);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(currentTexelOffset, 0.0f), surface5Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize), surface5Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface5Normal);

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize), surface5Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize), surface5Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface5Normal);

    currentTexelOffset += texelSize;

    // Back (X-)
    glm::vec3 surface6Normal = glm::vec3(-1.0f, .0f, .0f);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(currentTexelOffset, 0.0f), surface6Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize), surface6Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface6Normal);

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(currentTexelOffset + texelSize, texelSize), surface6Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(currentTexelOffset, texelSize), surface6Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(currentTexelOffset + texelSize, 0.0f), surface6Normal);
    
    setup(triangleCoordinates);
}
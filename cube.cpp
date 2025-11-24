#include "cube.h"

#include <iostream>

Cube::Cube(const float& size, const unsigned int& shader)
{
    this->shader = shader;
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

    // Surface 1
    glm::vec3 surface1Normal = glm::vec3(.0f, .0f, 1.0f);
    pushVertex(glm::vec3(size, size, size), glm::vec2(0.0f, 0.0f), surface1Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(0.0f, 1.0f), surface1Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f), surface1Normal);
    
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 1.0f), surface1Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(0.0f, 1.0f), surface1Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f), surface1Normal);
    
    // Surface 2
    glm::vec3 surface2Normal = glm::vec3(.0f, 1.0f, .0f);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 0.0f), surface2Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f), surface2Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(1.0f, 0.0f), surface2Normal);

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(1.0f, 1.0f), surface2Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f), surface2Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(1.0f, 0.0f), surface2Normal);
    
    // Surface 3
    glm::vec3 surface3Normal = glm::vec3(1.0f, .0f, .0f);
    pushVertex(glm::vec3(size, size, size), glm::vec2(0.0f, 0.0f), surface3Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f), surface3Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f), surface3Normal);
    
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(1.0f, 1.0f), surface3Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f), surface3Normal);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f), surface3Normal);
    
    // Surface 4
    glm::vec3 surface4Normal = glm::vec3(.0f, .0f, -1.0f);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(0.0f, 0.0f), surface4Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f), surface4Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f), surface4Normal);

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(1.0f, 1.0f), surface4Normal);
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f), surface4Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f), surface4Normal);
    
    // Surface 5
    glm::vec3 surface5Normal = glm::vec3(.0f, -1.0f, .0f);
    pushVertex(glm::vec3(size, size, size), glm::vec2(0.0f, 0.0f), surface5Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f), surface5Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(1.0f, 0.0f), surface5Normal);

    pushVertex(glm::vec3(-size, -size, size), glm::vec2(1.0f, 1.0f), surface5Normal);
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f), surface5Normal);
    pushVertex(glm::vec3(size, -size, size), glm::vec2(1.0f, 0.0f), surface5Normal);
    
    // Surface 6
    glm::vec3 surface6Normal = glm::vec3(-1.0f, .0f, .0f);
    pushVertex(glm::vec3(size, size, -size), glm::vec2(0.0f, 0.0f), surface6Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(0.0f, 1.0f), surface6Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f), surface6Normal);

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(1.0f, 1.0f), surface6Normal);
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(0.0f, 1.0f), surface6Normal);
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f), surface6Normal);
    
    setup(triangleCoordinates);
}
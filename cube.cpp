#include "cube.h"

#include <iostream>

Cube::Cube(const float& size)
{
    // helper function
    auto pushVertex = [&](const glm::vec3& position, const glm::vec2& uv)
    {
        triangleCoordinates.push_back(position.x);
        triangleCoordinates.push_back(position.y);
        triangleCoordinates.push_back(position.z);
        triangleCoordinates.push_back(uv.x);
        triangleCoordinates.push_back(uv.y);
    };

    // Surface 1
    pushVertex(glm::vec3(size, size, size), glm::vec2(0.0f, 0.0f));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f));
    
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f));
    
    // Surface 2
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 0.0f));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(1.0f, 0.0f));

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(1.0f, 1.0f));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(1.0f, 0.0f));
    
    // Surface 3
    pushVertex(glm::vec3(size, size, size), glm::vec2(0.0f, 0.0f));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f));
    
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(1.0f, 1.0f));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, size, -size), glm::vec2(1.0f, 0.0f));
    
    // Surface 4
    pushVertex(glm::vec3(size, -size, size), glm::vec2(0.0f, 0.0f));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f));

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(1.0f, 1.0f));
    pushVertex(glm::vec3(-size, -size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f));
    
    // Surface 5
    pushVertex(glm::vec3(size, size, size), glm::vec2(0.0f, 0.0f));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(1.0f, 0.0f));

    pushVertex(glm::vec3(-size, -size, size), glm::vec2(1.0f, 1.0f));
    pushVertex(glm::vec3(-size, size, size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, size), glm::vec2(1.0f, 0.0f));
    
    // Surface 6
    pushVertex(glm::vec3(size, size, -size), glm::vec2(0.0f, 0.0f));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f));

    pushVertex(glm::vec3(-size, -size, -size), glm::vec2(1.0f, 1.0f));
    pushVertex(glm::vec3(-size, size, -size), glm::vec2(0.0f, 1.0f));
    pushVertex(glm::vec3(size, -size, -size), glm::vec2(1.0f, 0.0f));
    
    setup(triangleCoordinates);
}
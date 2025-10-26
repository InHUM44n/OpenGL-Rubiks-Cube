#include "cube.h"

#include <iostream>

Cube::Cube(const float& size)
{
    std::vector<float> vertexData;

    // helper function
    auto pushVertex = [&](const glm::vec3& position, const glm::vec2& uv)
    {
        vertexData.push_back(position.x);
        vertexData.push_back(position.y);
        vertexData.push_back(position.z);
        vertexData.push_back(uv.x);
        vertexData.push_back(uv.y);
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
    
    setup(vertexData);
}
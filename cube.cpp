#include "cube.h"

#include <iostream>

Cube::Cube(const float& size)
{
    std::vector<glm::vec3> triangleCoordinatesVec3;
    // Fläche 1
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, -size));
    
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, -size));
    
    // Fläche 2
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, -size));

    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, -size));
    
    // Fläche 3
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, -size));
    
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, -size));
    
    // Fläche 4
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, -size));

    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, -size));
    
    // Fläche 5
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, size));

    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, size));
    
    // Fläche 6
    triangleCoordinatesVec3.push_back(glm::vec3(size, size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, -size));

    triangleCoordinatesVec3.push_back(glm::vec3(-size, -size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(-size, size, -size));
    triangleCoordinatesVec3.push_back(glm::vec3(size, -size, -size));
    
    triangleCoordinates.reserve(triangleCoordinates.size() * 3);
    for (const auto& v : triangleCoordinatesVec3) {
        triangleCoordinates.push_back(v.x);
        triangleCoordinates.push_back(v.y);
        triangleCoordinates.push_back(v.z);
    }
    
    std::vector<unsigned int> indices;
    
    setup(triangleCoordinates);
}
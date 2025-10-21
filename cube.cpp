#include "cube.h"

Cube::Cube(const float& size)
{
    // Fläche 1
    triangleCoordinates.push_back(glm::vec3(size, size, size));
    triangleCoordinates.push_back(glm::vec3(size, -size, size));
    triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    triangleCoordinates.push_back(glm::vec3(size, -size, -size));
    triangleCoordinates.push_back(glm::vec3(size, -size, size));
    triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    // Fläche 2
    triangleCoordinates.push_back(glm::vec3(-size, size, size));
    triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    triangleCoordinates.push_back(glm::vec3(-size, size, -size));

    triangleCoordinates.push_back(glm::vec3(-size, -size, -size));
    triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    
    // Fläche 3
    triangleCoordinates.push_back(glm::vec3(size, size, size));
    triangleCoordinates.push_back(glm::vec3(-size, size, size));
    triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    triangleCoordinates.push_back(glm::vec3(-size, size, size));
    triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    // Fläche 4
    triangleCoordinates.push_back(glm::vec3(size, -size, size));
    triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    triangleCoordinates.push_back(glm::vec3(size, -size, -size));

    triangleCoordinates.push_back(glm::vec3(-size, -size, -size));
    triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    triangleCoordinates.push_back(glm::vec3(size, -size, -size));
    
    // Fläche 5
    triangleCoordinates.push_back(glm::vec3(size, size, size));
    triangleCoordinates.push_back(glm::vec3(-size, size, size));
    triangleCoordinates.push_back(glm::vec3(size, -size, size));

    triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    triangleCoordinates.push_back(glm::vec3(-size, size, size));
    triangleCoordinates.push_back(glm::vec3(size, -size, size));
    
    // Fläche 6
    triangleCoordinates.push_back(glm::vec3(size, size, -size));
    triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    triangleCoordinates.push_back(glm::vec3(size, -size, -size));

    triangleCoordinates.push_back(glm::vec3(-size, -size, -size));
    triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    triangleCoordinates.push_back(glm::vec3(size, -size, -size));
}
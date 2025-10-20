#include "cube.h"

Cube::Cube(const float& size)
{
    // Fläche 1
    _triangleCoordinates.push_back(glm::vec3(size, size, size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    _triangleCoordinates.push_back(glm::vec3(size, -size, -size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    // Fläche 2
    _triangleCoordinates.push_back(glm::vec3(-size, size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, -size));

    _triangleCoordinates.push_back(glm::vec3(-size, -size, -size));
    _triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    
    // Fläche 3
    _triangleCoordinates.push_back(glm::vec3(size, size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, size));
    _triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    _triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, size));
    _triangleCoordinates.push_back(glm::vec3(size, size, -size));
    
    // Fläche 4
    _triangleCoordinates.push_back(glm::vec3(size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, -size));

    _triangleCoordinates.push_back(glm::vec3(-size, -size, -size));
    _triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, -size));
    
    // Fläche 5
    _triangleCoordinates.push_back(glm::vec3(size, size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, size));

    _triangleCoordinates.push_back(glm::vec3(-size, -size, size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, size));
    
    // Fläche 6
    _triangleCoordinates.push_back(glm::vec3(size, size, -size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, -size));

    _triangleCoordinates.push_back(glm::vec3(-size, -size, -size));
    _triangleCoordinates.push_back(glm::vec3(-size, size, -size));
    _triangleCoordinates.push_back(glm::vec3(size, -size, -size));
}
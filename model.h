#pragma once
#include <glm/glm.hpp>
#include <vector>

class IModel
{
public:
    virtual ~IModel() {}
    const std::vector<glm::vec3>& getVerts() {return _triangleCoordinates;};
protected:
    std::vector<glm::vec3> _triangleCoordinates;
};
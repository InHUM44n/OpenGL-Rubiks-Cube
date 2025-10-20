#pragma once
#include "model.h"

class Empty : public IModel
{
public:
    Empty() {_triangleCoordinates = std::vector<glm::vec3>();}
};
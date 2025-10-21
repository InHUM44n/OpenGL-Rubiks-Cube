#pragma once
#include "model.h"

class Empty : public IModel
{
public:
    Empty() {triangleCoordinates = std::vector<glm::vec3>();}
};
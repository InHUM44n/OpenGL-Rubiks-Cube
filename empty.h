#pragma once
#include "model.h"

// An Empty is a Model without vertices
// It can be used to attach children, grouping them together under a unified transform.
class Empty : public IModel
{
public:
    Empty() {triangleCoordinates = std::vector<float>();}
};
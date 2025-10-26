#pragma once

#include "model.h"

class RubiksCubePart : public IModel
{
public:
    RubiksCubePart(const float& size);
    RubiksCubePart() : RubiksCubePart(1.0f) {}
};
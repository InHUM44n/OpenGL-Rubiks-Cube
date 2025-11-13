#pragma once

#include "model.h"

// A RubiksCubePart is a single Cubelet in the 3x3x3 Rubik's Cube.
class RubiksCubePart : public IModel
{
public:
    RubiksCubePart(const float& size);
    RubiksCubePart() : RubiksCubePart(1.0f) {}
};
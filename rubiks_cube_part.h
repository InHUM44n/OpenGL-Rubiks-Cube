#pragma once

#include "cube.h"

class RubiksCubePart : public Cube
{
public:
    RubiksCubePart(const float& size);
    RubiksCubePart() : RubiksCubePart(1.0f) {}
};
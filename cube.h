#pragma once
#include "model.h"

class Cube : public IModel
{
public:
    Cube(const float& size);
    Cube() : Cube(1.0f) {}
};
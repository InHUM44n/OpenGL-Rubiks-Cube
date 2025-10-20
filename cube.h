#pragma once
#include "model.h"

class Cube : public IModel
{
public:
    Cube(float size);
    Cube() : Cube(1.0f) {}
};
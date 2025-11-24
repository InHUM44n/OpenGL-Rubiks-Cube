#pragma once
#include "model.h"

// A normal cube model
class Cube : public IModel
{
public:
    Cube(const float& size, const unsigned int& shader);
    Cube(const unsigned int& shader) : Cube(1.0f, shader) {}
};
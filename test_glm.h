#pragma once

#include "game_interface.h"
#include <glm/glm.hpp>
#include <glm/ext.hpp>

class TestGlm : public GameInterface
{
public:
    TestGlm() {};
    virtual void Initialize();
    virtual void Update(double deltaTime);
    virtual void ClearResources();
};
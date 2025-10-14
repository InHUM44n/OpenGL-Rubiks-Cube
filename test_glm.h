#pragma once

#include "game_interface.h"

class TestGlm : public GameInterface
{
public:
    TestGlm() {};
    virtual void Initialize();
    virtual void Update(double deltaTime);
    virtual void ClearResources();
};
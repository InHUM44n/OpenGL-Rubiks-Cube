#pragma once

#include "game_interface.h"
#include "cube.h"
#include "ShaderUtil.h"

class RubiksCube : public GameInterface
{
public:
    enum class Face
    {
        Top,
        Bottom,
        Front,
        Back,
        Left,
        Right
    };
    enum class Selection
    {
        Left,
        Right,
        Top,
        Bottom,
        Mid
    };
    enum class Direction
    {
        Up,
        Down,
        Left,
        Right
    };
    virtual void Initialize();
private:
    void rotate(RubiksCube::Face facing, RubiksCube::Selection selected, RubiksCube::Direction direction);
    Cube parts[3][3][3];
};
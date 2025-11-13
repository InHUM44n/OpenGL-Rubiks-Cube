#pragma once

// helper class for keypad rotation
// x and y are rotated around (1,1) on a 3x3 grid from (0,0) in the bottom left to (2,2) in the top right.
class KeypadRotation
{
public:
    static void apply(int remainingRotationSteps, int& x, int& y);
};
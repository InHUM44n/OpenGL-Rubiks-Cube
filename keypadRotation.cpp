#include "keypadRotation.h"

void KeypadRotation::apply(int remainingRotationSteps, int& x, int& y)
{
    for (int remainingRotations = remainingRotationSteps; remainingRotations > 0; remainingRotations--)
    {
        switch (x)
        {
        case 0:
            switch (y)
            {
            case 0:
                y = 2;
                break;
            case 1:
                x = 1;
                y = 2;
                break;
            case 2:
                x = 2;
                break;
            }
            break;
        case 1:
            switch (y)
            {
            case 0:
                x = 0;
                y = 1;
                break;
            case 1:
                x = 1;
                y = 1;
                break;
            case 2:
                x = 2;
                y = 1;
                break;
            }
            break;
        case 2:
            switch (y)
            {
            case 0:
                x = 0;
                break;
            case 1:
                x = 1;
                y = 0;
                break;
            case 2:
                y = 0;
                break;
            }
            break;
        }
    }
}
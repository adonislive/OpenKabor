
// 0x0052160f EQSwitch::TopSpeed (Mac, PPC, MMOBUGS EQClasses.h:5803; our earlier name CalculateDoorMovementParameters): a
// spinner's top speed, and its acceleration through movementSpeedPtr
// Source shape: 'float retval = 0.0f' before the switch hoists the FLDZ.

#include "EQSwitch.h"

float EQSwitch::TopSpeed(float* movementSpeedPtr)   // 0x0052160f
{
    unsigned char dt = SwitchType;
    float retval = 0.0f;
    switch (dt) {
        case 0x64:
        case 0x69:
            retval = 3.0f;
            if (movementSpeedPtr) *movementSpeedPtr = 0.025f;
            break;
        case 0x65:
        case 0x6a:
            retval = 9.0f;
            if (movementSpeedPtr) *movementSpeedPtr = 0.075f;
            break;
        case 0x66:
        case 0x6b:
            retval = 15.0f;
            if (movementSpeedPtr) *movementSpeedPtr = 0.125f;
            break;
        case 0x73:
        case 0x74:
            retval = 45.0f;
            if (movementSpeedPtr) *movementSpeedPtr = 0.375f;
            break;
    }
    return retval;
}

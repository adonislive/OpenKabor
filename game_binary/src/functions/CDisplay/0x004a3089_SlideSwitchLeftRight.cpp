extern const float g_0x005e84fc;   // 0x005e84fc .rdata 384.0f (const: the binary holds it in .rdata; defined in EQSwitch_data.cpp)
extern const float g_0x005e8504;   // 0x005e8504 .rdata 22.0f (const; defined in EQSwitch_data.cpp)
#include "EQPlayer.h"
#include "EQSwitch.h"
// 0x004a3089 SlideSwitchLeftRight
// MMOBUGS's list (EQClasses.cpp:3377), Mac (__ZN8CDisplay20SlideSwitchLeftRightEP8EQSwitchfif) and PPC
// (SlideSwitchLeftRight__8CDisplayFP8EQSwitchfif) name it, a CDisplay member there; ours was EQSwitch_UpdateDoorPosition, its
// file in functions/EQSwitch. It moves a sliding switch along its Y or X, by its Heading.
// __stdcall(doorPtr, defaultSpeed, changeStateOnComplete, deltaTime), RET 0x10
// doorPtr is the EQSwitch the two member calls run on.

// Left on purpose (measured): Mac's CDisplay::SlideSwitchLeftRight 0x004a3089 (ProcessSwitches 0x004a3237 calls it, this in ECX), kept a
// free stdcall function: declaring it in CDisplay.h changes EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4 (see the note in 0x004a3237).
char __stdcall SlideSwitchLeftRight(EQSwitch* doorPtr, float defaultSpeed, int changeStateOnComplete, float deltaTime)   // 0x004a3089
{
    float movementLimit = 0.0f;
    int zero = 0;
    char result = 0;

    float spd;
    if (defaultSpeed != 0.0f)   // 0x005e6f4c
        spd = defaultSpeed;
    else
        spd = 0.35f;

    unsigned char sel = doorPtr->SwitchType;
    switch (sel) {
    case 10: case 11: case 12:
        movementLimit = 8.0f;   // 0x005e794c
        break;
    case 15: case 16: case 17:
        movementLimit = 10.0f;   // 0x005e6f58
        break;
    case 20: case 21: case 22:
        movementLimit = 14.0f;   // 0x005e7978
        break;
    case 79:
    case 81:
        spd = -spd;
    case 25: case 26: case 27:
    case 78:
    case 80:
        movementLimit = doorPtr->GetCustomMoveDistance();   // 0x0052230e
        if (movementLimit == 0.0f)   // 0x005e6f4c
            movementLimit = g_0x005e8504;
        break;
    }

    if (spd < 0.0f)   // 0x005e6f4c
        movementLimit = -movementLimit;

    float* cur;   // the coordinate it moves: Y or X
    float* def;   // its default
    if (doorPtr->Heading == 128.0f) {   // 0x005e8500
        cur = &doorPtr->Y;
        def = &doorPtr->DefaultY;
    } else if (doorPtr->Heading == 256.0f) {   // 0x005e84dc
        cur = &doorPtr->X;
        def = &doorPtr->DefaultX;
    } else {
        if (doorPtr->Heading == g_0x005e84fc) {
            cur = &doorPtr->Y;
            def = &doorPtr->DefaultY;
        } else {
            cur = &doorPtr->X;
            def = &doorPtr->DefaultX;
        }
        spd = -spd;
        movementLimit = -movementLimit;
    }

    float targetPosition = movementLimit + *def;
    if (movementLimit < 0.0f)   // 0x005e6f4c
        movementLimit = -movementLimit;

    float value;
    if (doorPtr->State == 2) {
        float pd = spd * deltaTime + *cur;
        *cur = pd;
        value = pd - *def;
        if ((value < 0.0f ? -value : value) < movementLimit)   // 0x005e6f4c
            goto done;
        *cur = targetPosition;
        result = 1;
        if (changeStateOnComplete != zero)
            (doorPtr->*(void (EQSwitch::*)(int, int, int))&EQSwitch::ChangeState)(1, zero, zero);   // 0x00521815 (re-typed member pointer on purpose: the caller's int arguments kept)
    } else {
        value = *cur - spd * deltaTime;
        *cur = value;
        value = value - targetPosition;
        if ((value < 0.0f ? -value : value) < movementLimit)   // 0x005e6f4c
            goto done;
        *cur = *def;
        result = 1;
        if (changeStateOnComplete != zero)
            (doorPtr->*(void (EQSwitch::*)(int, int, int))&EQSwitch::ChangeState)(zero, zero, zero);   // 0x00521815 (re-typed member pointer on purpose: the caller's int arguments kept)
    }

done:
    return result;
}

#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CButtonDrawTemplate.h"

// 0x00570ac0 CButtonDrawTemplate::CButtonDrawTemplate, the default ctor out of line: the ten animation pointers set to 0 (was the stand-in initializeStringArray_t)
CButtonDrawTemplate::CButtonDrawTemplate()   // 0x00570ac0
{
    Normal = 0;
    Pressed = 0;
    Flyby = 0;
    Disabled = 0;
    PressedFlyby = 0;
    NormalDecal = 0;
    PressedDecal = 0;
    FlybyDecal = 0;
    DisabledDecal = 0;
    PressedFlybyDecal = 0;
}

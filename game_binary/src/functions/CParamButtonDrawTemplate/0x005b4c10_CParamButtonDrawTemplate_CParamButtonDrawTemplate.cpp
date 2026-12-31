// 0x005b4c10 CParamButtonDrawTemplate::CParamButtonDrawTemplate (Mac, MMOBUGS EQClasses.h:3089): CParamClass's constructor (0x005b2540),
// then class index 7, the name "ButtonDrawTemplate" and the ten animation ids 0. Its object also gives the dtor 0x00597c70 and
// the deleting dtor 0x00597ce0 (compiler_generated.txt; /Ot stays on to the end of the file for them).
#pragma optimize("t", on)
#include "CParamButtonDrawTemplate.h"

// 0x005b4c10
CParamButtonDrawTemplate::CParamButtonDrawTemplate()
{
    ClassIdx = 7;
    ClassName = "ButtonDrawTemplate";  // 0x00576190; 0x0062ba38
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


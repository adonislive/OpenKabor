
// 0x005b2a30 CParamSize::CParamSize (Mac, MMOBUGS EQClasses.h:3389): ClassIdx 3, ClassName "Size", CX and CY 0 (the CParam base built first)

#pragma optimize("t", on)

#include "CXStr.h"

#include "CParamSize.h"

// 0x005b2a30
CParamSize::CParamSize()
{
    ClassIdx = 3;
    ClassName = "Size";  // 0x00576190 CXStr::operator=(const char*); 0x0062ba70
    CX = 0;
    CY = 0;
}

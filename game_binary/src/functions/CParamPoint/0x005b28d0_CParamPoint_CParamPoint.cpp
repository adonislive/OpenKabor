
// 0x005b28d0 CParamPoint::CParamPoint (Mac, MMOBUGS EQClasses.h:3310): ClassIdx 2, ClassName "Point", X and Y 0 (the CParam base built first)

#pragma optimize("t", on)

#include "CXStr.h"

#include "CParamPoint.h"

// 0x005b28d0
CParamPoint::CParamPoint()
{
    ClassIdx = 2;
    ClassName = "Point";  // 0x00576190 CXStr::operator=(const char*); 0x0062ba78
    X = 0;
    Y = 0;
}


// 0x005afce0 CParamSize::operator= (MMOBUGS EQClasses.h:3390): copies src's CXMLData fields (the names with CXStr::operator= 0x00576140)
// and its CX, CY; returns this. CParamPoint::operator= 0x005afce0 (MMOBUGS EQClasses.h:3311) is the same code, folded (below)
#include "CXStr.h"

#pragma optimize("t", on)
#include "CParamSize.h"
CParamSize& CParamSize::operator=(const CParamSize& src)   // 0x005afce0
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    CX = src.CX;
    CY = src.CY;
    return *this;
}

#include "CParamPoint.h"
CParamPoint& CParamPoint::operator=(const CParamPoint& src)   // the same code as CParamSize's 0x005afce0, folded (compiler_generated.txt fold line)
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    X = src.X;
    Y = src.Y;
    return *this;
}
#pragma optimize("", on)

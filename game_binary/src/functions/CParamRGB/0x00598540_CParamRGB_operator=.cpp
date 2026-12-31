
// 0x00598540 CParamRGB::operator= (MMOBUGS EQClasses.h:3327 operator=(const CParamRGB&)): copies the CParamClass fields (the strings
// by CXStr::operator= 0x00576140) and Alpha, R, G, B; returns itself; CParamScrollbarDrawTemplate::operator= 0x005981d0 copies
// MiddleTint with it
#include "CXStr.h"

#pragma optimize("t", on)
#include "CParamRGB.h"
CParamRGB& CParamRGB::operator=(const CParamRGB& src)   // 0x00598540
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    Alpha = src.Alpha;
    R = src.R;
    G = src.G;
    B = src.B;
    return *this;
}
#pragma optimize("", on)

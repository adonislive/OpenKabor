
// 0x005984f0 CParamClass::operator= (Mac, MMOBUGS EQClasses.h:3106 operator=(const CParamClass&)): copies the CXMLData fields (four
// ints, the class and item names) and Item (the strings by CXStr::operator= 0x00576140); returns itself;
// CParamScrollbarDrawTemplate::operator= 0x005981d0 copies its thumb's CParamClass part with it
#include "CXStr.h"

#pragma optimize("t", on)
#include "CParamClass.h"
CParamClass& CParamClass::operator=(const CParamClass& src)   // 0x005984f0
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    return *this;
}
#pragma optimize("", on)

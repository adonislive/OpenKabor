
// 0x00598440 CParamButtonDrawTemplate::operator= (Mac, MMOBUGS EQClasses.h:3090 operator=(const CParamButtonDrawTemplate&)):
// copies the CParamClass fields (the strings by CXStr::operator= 0x00576140) and the ten animation ids; returns itself

#include "CXStr.h"

#pragma optimize("t", on)
#include "CParamButtonDrawTemplate.h"
CParamButtonDrawTemplate& CParamButtonDrawTemplate::operator=(const CParamButtonDrawTemplate& src)   // 0x00598440
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    Normal = src.Normal;
    Pressed = src.Pressed;
    Flyby = src.Flyby;
    Disabled = src.Disabled;
    PressedFlyby = src.PressedFlyby;
    NormalDecal = src.NormalDecal;
    PressedDecal = src.PressedDecal;
    FlybyDecal = src.FlybyDecal;
    DisabledDecal = src.DisabledDecal;
    PressedFlybyDecal = src.PressedFlybyDecal;
    return *this;
}
//: eqgame's run after this function holds the pick-any ??_GCXMLData 0x005984d0.
// The helper below is never called (/OPT:REF drops it); VC6 compiles the copies it references right after it, and
// only a CXMLData copy constructor's vptr store makes VC6 emit CXMLData's vtable and its ??_G here.
CXMLData* tu_context_00598440(const CXMLData* p) { return new CXMLData(*p); }   // Link-steering item, NOT recovered source
#pragma optimize("", on)

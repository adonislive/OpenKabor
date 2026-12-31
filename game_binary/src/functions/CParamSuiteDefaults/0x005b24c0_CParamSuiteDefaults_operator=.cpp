// 0x005b24c0 CParamSuiteDefaults::operator= (MMOBUGS EQClasses.h:3564): copies src's CParamClass fields (the strings by
// CXStr::operator= 0x00576140), DefaultWindowDrawTemplate and the six cursors; returns this

#include "CXStr.h"
#include "CParamSuiteDefaults.h"

#pragma optimize("t", on)
CParamSuiteDefaults& CParamSuiteDefaults::operator=(const CParamSuiteDefaults& source)   // 0x005b24c0
{
    RefCount = source.RefCount;
    ClassIdx = source.ClassIdx;
    ItemIdx = source.ItemIdx;
    Unknown10 = source.Unknown10;
    ClassName = source.ClassName; // 0x00576140
    ItemName = source.ItemName; // 0x00576140
    Item = source.Item; // 0x00576140
    DefaultWindowDrawTemplate = source.DefaultWindowDrawTemplate;
    CursorDefault = source.CursorDefault;
    CursorResizeNS = source.CursorResizeNS;
    CursorResizeEW = source.CursorResizeEW;
    CursorResizeNESW = source.CursorResizeNESW;
    CursorResizeNWSE = source.CursorResizeNWSE;
    CursorDrag = source.CursorDrag;
    return *this;
}
#pragma optimize("", on)

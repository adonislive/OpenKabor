
// 0x00598380 CParamFrameTemplate::operator= (Mac, MMOBUGS EQClasses.h:3184 operator=(const CParamFrameTemplate&)): copies the
// CParamClass fields (the strings by CXStr::operator= 0x00576140), the 13 piece ids and the four overlaps; returns itself

#pragma optimize("t", on)

#include "CXStr.h"
#include "CParamFrameTemplate.h"

CParamFrameTemplate& CParamFrameTemplate::operator=(const CParamFrameTemplate& src)   // 0x00598380
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName;
    ItemName = src.ItemName;
    Item = src.Item;
    TopLeft = src.TopLeft;
    Top = src.Top;
    TopRight = src.TopRight;
    RightTop = src.RightTop;
    Right = src.Right;
    RightBottom = src.RightBottom;
    BottomRight = src.BottomRight;
    Bottom = src.Bottom;
    BottomLeft = src.BottomLeft;
    LeftTop = src.LeftTop;
    Left = src.Left;
    LeftBottom = src.LeftBottom;
    Middle = src.Middle;
    OverlapLeft = src.OverlapLeft;
    OverlapTop = src.OverlapTop;
    OverlapRight = src.OverlapRight;
    OverlapBottom = src.OverlapBottom;
    return *this;
}

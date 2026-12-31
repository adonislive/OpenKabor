#include "CParamRGB.h"
#include "CParamClass.h"

// 0x005981d0 CParamScrollbarDrawTemplate::operator= (Mac, MMOBUGS EQClasses.h:3374 operator=(const CParamScrollbarDrawTemplate&)):
// copies the CParamClass fields, both buttons (each: CXMLData::operator= 0x005985b0, then Item and its ten animation ids), the thumb
// (CParamClass::operator= 0x005984f0, then its 13 piece ids and four overlaps), the middle texture's name, the middle tint
// (CParamRGB::operator= 0x00598540) and SavedCursors (ArrayClass2<CXMLSOMCursor>::operator= 0x00592040); returns itself
// Source shape: each button and the thumb is copied through local pointers to the two members (srcButton / dp), the form that gives
// eqgame's code

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamScrollbarDrawTemplate.h"

#pragma optimize("t", on)
CParamScrollbarDrawTemplate& CParamScrollbarDrawTemplate::operator=(const CParamScrollbarDrawTemplate& src)   // 0x005981d0
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    {
        const CParamButtonDrawTemplate* srcButton = &src.UpButton;
        CParamButtonDrawTemplate* dp = &UpButton;
        dp->CXMLData::operator=(*srcButton);   // 0x005985b0
        dp->Item = srcButton->Item; // 0x00576140
        dp->Normal = srcButton->Normal;
        dp->Pressed = srcButton->Pressed;
        dp->Flyby = srcButton->Flyby;
        dp->Disabled = srcButton->Disabled;
        dp->PressedFlyby = srcButton->PressedFlyby;
        dp->NormalDecal = srcButton->NormalDecal;
        dp->PressedDecal = srcButton->PressedDecal;
        dp->FlybyDecal = srcButton->FlybyDecal;
        dp->DisabledDecal = srcButton->DisabledDecal;
        dp->PressedFlybyDecal = srcButton->PressedFlybyDecal;
    }
    {
        const CParamButtonDrawTemplate* srcButton = &src.DownButton;
        CParamButtonDrawTemplate* dp = &DownButton;
        dp->CXMLData::operator=(*srcButton);   // 0x005985b0
        dp->Item = srcButton->Item; // 0x00576140
        dp->Normal = srcButton->Normal;
        dp->Pressed = srcButton->Pressed;
        dp->Flyby = srcButton->Flyby;
        dp->Disabled = srcButton->Disabled;
        dp->PressedFlyby = srcButton->PressedFlyby;
        dp->NormalDecal = srcButton->NormalDecal;
        dp->PressedDecal = srcButton->PressedDecal;
        dp->FlybyDecal = srcButton->FlybyDecal;
        dp->DisabledDecal = srcButton->DisabledDecal;
        dp->PressedFlybyDecal = srcButton->PressedFlybyDecal;
    }
    {
        const CParamFrameTemplate* srcButton = &src.Thumb;
        CParamFrameTemplate* dp = &Thumb;
        dp->CParamClass::operator=(*srcButton); // 0x005984f0
        dp->TopLeft = srcButton->TopLeft;
        dp->Top = srcButton->Top;
        dp->TopRight = srcButton->TopRight;
        dp->RightTop = srcButton->RightTop;
        dp->Right = srcButton->Right;
        dp->RightBottom = srcButton->RightBottom;
        dp->BottomRight = srcButton->BottomRight;
        dp->Bottom = srcButton->Bottom;
        dp->BottomLeft = srcButton->BottomLeft;
        dp->LeftTop = srcButton->LeftTop;
        dp->Left = srcButton->Left;
        dp->LeftBottom = srcButton->LeftBottom;
        dp->Middle = srcButton->Middle;
        dp->OverlapLeft = srcButton->OverlapLeft;
        dp->OverlapTop = srcButton->OverlapTop;
        dp->OverlapRight = srcButton->OverlapRight;
        dp->OverlapBottom = srcButton->OverlapBottom;
    }
    MiddleTextureInfo = src.MiddleTextureInfo; // 0x00576140
    (MiddleTint = src.MiddleTint); // 0x00598540
    SavedCursors.operator=(src.SavedCursors);   // 0x00592040
    return *this;
}
#pragma optimize("", on)

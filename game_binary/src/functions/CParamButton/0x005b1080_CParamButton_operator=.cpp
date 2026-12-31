#include "CParamScreenPiece.h"
#include "CXMLData.h"
// 0x005b1080 CParamButton::operator= (Mac, MMOBUGS EQClasses.h:3074): copies src's screen piece (CParamScreenPiece::operator= 0x005afe00),
// the control's styles, TooltipReference and DrawTemplate, then its own fields (Style_Checkbox to DecalSize, the two last field by
// field) and SavedCursors; returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamButton.h"

#pragma optimize("t", on)
CParamButton& CParamButton::operator=(const CParamButton& src)   // 0x005b1080
{
    CParamScreenPiece::operator=(src); // 0x005afe00
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    Style_Checkbox = src.Style_Checkbox;
    RadioGroup = src.RadioGroup; // 0x00576140
    Text = src.Text; // 0x00576140
    const CParamButtonDrawTemplate* ss1 = &src.ButtonDrawTemplate;
    CParamButtonDrawTemplate* ts1 = &ButtonDrawTemplate;
    ts1->CXMLData::operator=(*ss1); // 0x005985b0
    ts1->Item = ss1->Item; // 0x00576140
    ts1->Normal = ss1->Normal;
    ts1->Pressed = ss1->Pressed;
    ts1->Flyby = ss1->Flyby;
    ts1->Disabled = ss1->Disabled;
    ts1->PressedFlyby = ss1->PressedFlyby;
    ts1->NormalDecal = ss1->NormalDecal;
    ts1->PressedDecal = ss1->PressedDecal;
    ts1->FlybyDecal = ss1->FlybyDecal;
    ts1->DisabledDecal = ss1->DisabledDecal;
    ts1->PressedFlybyDecal = ss1->PressedFlybyDecal;
    SoundPressed = src.SoundPressed; // 0x00576140
    SoundUp = src.SoundUp; // 0x00576140
    SoundFlyby = src.SoundFlyby; // 0x00576140
    DecalOffset.RefCount = src.DecalOffset.RefCount;
    DecalOffset.ClassIdx = src.DecalOffset.ClassIdx;
    DecalOffset.ItemIdx = src.DecalOffset.ItemIdx;
    DecalOffset.Unknown10 = src.DecalOffset.Unknown10;
    DecalOffset.ClassName = src.DecalOffset.ClassName; // 0x00576140
    DecalOffset.ItemName = src.DecalOffset.ItemName; // 0x00576140
    DecalOffset.X = src.DecalOffset.X;
    DecalOffset.Y = src.DecalOffset.Y;
    DecalSize.RefCount = src.DecalSize.RefCount;
    DecalSize.ClassIdx = src.DecalSize.ClassIdx;
    DecalSize.ItemIdx = src.DecalSize.ItemIdx;
    DecalSize.Unknown10 = src.DecalSize.Unknown10;
    DecalSize.ClassName = src.DecalSize.ClassName; // 0x00576140
    DecalSize.ItemName = src.DecalSize.ItemName; // 0x00576140
    DecalSize.CX = src.DecalSize.CX;
    DecalSize.CY = src.DecalSize.CY;
    ArrayClass2<CXMLSOMCursor>* srcH = const_cast<ArrayClass2<CXMLSOMCursor>*>(&src.SavedCursors);
    ArrayClass2<CXMLSOMCursor>* dstH = &SavedCursors;
    if (dstH != srcH) {
        dstH->CXMLSOMNode_resizeHashTable(0);
        if (srcH->Count != 0) {
            dstH->Assure(srcH->Count);   // 0x00592130
            if (dstH->Valid) {
                int i = 0;
                while (i < srcH->Count) {
                    dstH->GetElementRefIdx(i).operator=(srcH->GetElementRefIdx(i));   // 0x00592490 x2, 0x00592430
                    ++i;
                }
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

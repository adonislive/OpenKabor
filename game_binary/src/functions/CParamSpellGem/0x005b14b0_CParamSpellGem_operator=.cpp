#include "CParamSize.h"
#include "CParamRGB.h"
#include "CParamClass.h"
// 0x005b14b0 CParamSpellGem::operator= (MMOBUGS EQClasses.h:3438): copies src's CParamClass part (CParamClass::operator= 0x005984f0),
// the screen-piece fields (Location and Size by CParamPoint::operator= / CParamSize::operator= 0x005afce0, TextColor by
// CParamRGB::operator= 0x00598540, the screen piece's SavedCursors by ArrayClass2<CXMLSOMCursor>::operator= 0x00592040), the control's
// styles, TooltipReference, DrawTemplate, SpellGemDrawTemplate (field by field) and the spell icon offsets, then its own SavedCursors
// (resized, then each cursor assigned); returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamSpellGem.h"

#pragma optimize("t", on)
CParamSpellGem& CParamSpellGem::operator=(const CParamSpellGem& src)   // 0x005b14b0
{
    CParamClass::operator=(src); // 0x005984f0
    ScreenID = src.ScreenID; // 0x00576140
    Font = src.Font;
    RelativePosition = src.RelativePosition;
    Location = src.Location; // 0x005afce0
    Size = src.Size; // 0x005afce0
    AutoStretch = src.AutoStretch;
    TopAnchorToTop = src.TopAnchorToTop;
    LeftAnchorToLeft = src.LeftAnchorToLeft;
    BottomAnchorToTop = src.BottomAnchorToTop;
    RightAnchorToLeft = src.RightAnchorToLeft;
    TopAnchorOffset = src.TopAnchorOffset;
    BottomAnchorOffset = src.BottomAnchorOffset;
    LeftAnchorOffset = src.LeftAnchorOffset;
    RightAnchorOffset = src.RightAnchorOffset;
    Text = src.Text; // 0x00576140
    TextColor = src.TextColor; // 0x00598540
    CParamScreenPiece::SavedCursors.operator=(src.CParamScreenPiece::SavedCursors);   // 0x00592040
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    SpellGemDrawTemplate.RefCount = src.SpellGemDrawTemplate.RefCount;
    SpellGemDrawTemplate.ClassIdx = src.SpellGemDrawTemplate.ClassIdx;
    SpellGemDrawTemplate.ItemIdx = src.SpellGemDrawTemplate.ItemIdx;
    SpellGemDrawTemplate.Unknown10 = src.SpellGemDrawTemplate.Unknown10;
    SpellGemDrawTemplate.ClassName = src.SpellGemDrawTemplate.ClassName; // 0x00576140
    SpellGemDrawTemplate.ItemName = src.SpellGemDrawTemplate.ItemName; // 0x00576140
    SpellGemDrawTemplate.Item = src.SpellGemDrawTemplate.Item; // 0x00576140
    SpellGemDrawTemplate.Holder = src.SpellGemDrawTemplate.Holder;
    SpellGemDrawTemplate.Background = src.SpellGemDrawTemplate.Background;
    SpellGemDrawTemplate.Highlight = src.SpellGemDrawTemplate.Highlight;
    SpellIconOffsetX = src.SpellIconOffsetX;
    SpellIconOffsetY = src.SpellIconOffsetY;
    const ArrayClass2<CXMLSOMCursor>* srcH = &src.SavedCursors;
    ArrayClass2<CXMLSOMCursor>* dstH = &SavedCursors;
    if (dstH != srcH) {
        dstH->Assure(0);   // 0x00592130
        if (dstH->Pages != 0)
            dstH->Count = 0;
        if (srcH->Count != 0) {
            dstH->Assure(srcH->Count);   // 0x00592130
            if (dstH->Valid && srcH->Count > 0) {
                int i = 0;
                do {
                    CXMLSOMCursor* srcEntry = &srcH->Pages[i >> srcH->PageShift][i & srcH->PageMask];
                    CXMLSOMCursor* dstEntry = &dstH->Pages[i >> dstH->PageShift][i & dstH->PageMask];
                    dstEntry->operator=(*srcEntry);   // 0x00592430
                    i++;
                } while (i < srcH->Count);
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

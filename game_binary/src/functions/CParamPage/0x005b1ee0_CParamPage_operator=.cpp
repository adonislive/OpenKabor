#include "CParamScreenPiece.h"
#include "CXMLData.h"
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x005b1ee0 CParamPage::operator= (Mac, MMOBUGS EQClasses.h:3295): copies src's screen piece (CParamScreenPiece::operator= 0x005afe00),
// the control's styles, TooltipReference and DrawTemplate, then TabText, TabTextColor and TabTextActiveColor (field by field), TabIcon,
// TabIconActive, Pieces and its own SavedCursors (each resized, then each element assigned); returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "CParamPage.h"

#pragma optimize("t", on)
CParamPage& CParamPage::operator=(const CParamPage& src)   // 0x005b1ee0
{
    CParamScreenPiece::operator=(src); // 0x005afe00
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    TabText = src.TabText; // 0x00576140
    const CParamRGB* ss1 = &src.TabTextColor;
    CParamRGB* ts1 = &TabTextColor;
    ts1->CXMLData::operator=(*ss1); // 0x005985b0
    ts1->Item = ss1->Item; // 0x00576140
    ts1->Alpha = ss1->Alpha;
    ts1->R = ss1->R;
    ts1->G = ss1->G;
    ts1->B = ss1->B;
    const CParamRGB* ss2 = &src.TabTextActiveColor;
    CParamRGB* ts2 = &TabTextActiveColor;
    ts2->CXMLData::operator=(*ss2); // 0x005985b0
    ts2->Item = ss2->Item; // 0x00576140
    ts2->Alpha = ss2->Alpha;
    ts2->R = ss2->R;
    ts2->G = ss2->G;
    ts2->B = ss2->B;
    TabIcon = src.TabIcon;
    TabIconActive = src.TabIconActive;
    const ArrayClass2<int>* srcArr = &src.Pieces;
    ArrayClass2<int>* dstArr = &Pieces;
    if (dstArr != srcArr) {
        dstArr->Assure(0);
        if (dstArr->Pages) dstArr->Count = 0;
        if (srcArr->Count) {
            dstArr->Assure(srcArr->Count);
            if (dstArr->Valid) {
                int i = 0;
                while (i < srcArr->Count) {
                    dstArr->Pages[i >> dstArr->PageShift][dstArr->PageMask & i] = srcArr->Pages[i >> srcArr->PageShift][srcArr->PageMask & i];
                    ++i;
                }
            }
            dstArr->Count = srcArr->Count;
        }
    }
    const ArrayClass2<CXMLSOMCursor>* srcH = &src.SavedCursors;
    ArrayClass2<CXMLSOMCursor>* dstH = &SavedCursors;
    if (dstH != srcH) {
        dstH->Assure(0);   // 0x00592130
        if (dstH->Pages != 0)
            dstH->Count = 0;
        int srcCount = srcH->Count;
        if (srcCount != 0) {
            dstH->Assure(srcCount);   // 0x00592130
            if (dstH->Valid && srcH->Count > 0) {
                int i = 0;
                do {
                    dstH->GetElementRefIdx(i).operator=(srcH->GetElementRefIdx(i));   // 0x00592490 x2, 0x00592430
                    i++;
                } while (i < srcH->Count);
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

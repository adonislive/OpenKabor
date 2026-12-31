#include "CParamScreenPiece.h"
#include "CXMLData.h"
// 0x005b12e0 CParamGauge::operator= (Mac, MMOBUGS EQClasses.h:3200): copies src's screen piece (CParamScreenPiece::operator= 0x005afe00),
// the control's styles, TooltipReference and DrawTemplate, then GaugeDrawTemplate, EQType, FillTint, DrawLinesFill, LinesFillTint
// (the template and the two tints field by field), the text and gauge offsets, and its own SavedCursors (resized, then each cursor
// assigned); returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamGauge.h"

#pragma optimize("t", on)
CParamGauge& CParamGauge::operator=(const CParamGauge& src)   // 0x005b12e0
{
    CParamScreenPiece::operator=(src); // 0x005afe00
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    const CParamGaugeDrawTemplate* ss1 = &src.GaugeDrawTemplate;
    CParamGaugeDrawTemplate* ts1 = &GaugeDrawTemplate;
    ts1->CXMLData::operator=(*ss1); // 0x005985b0
    ts1->Item = ss1->Item; // 0x00576140
    ts1->Background = ss1->Background;
    ts1->Fill = ss1->Fill;
    ts1->Lines = ss1->Lines;
    ts1->LinesFill = ss1->LinesFill;
    ts1->EndCapRight = ss1->EndCapRight;
    ts1->EndCapLeft = ss1->EndCapLeft;
    EQType = src.EQType;
    const CParamRGB* ss2 = &src.FillTint;
    CParamRGB* ts2 = &FillTint;
    ts2->CXMLData::operator=(*ss2); // 0x005985b0
    ts2->Item = ss2->Item; // 0x00576140
    ts2->Alpha = ss2->Alpha;
    ts2->R = ss2->R;
    ts2->G = ss2->G;
    ts2->B = ss2->B;
    DrawLinesFill = src.DrawLinesFill;
    const CParamRGB* ss3 = &src.LinesFillTint;
    CParamRGB* ts3 = &LinesFillTint;
    ts3->CXMLData::operator=(*ss3); // 0x005985b0
    ts3->Item = ss3->Item; // 0x00576140
    ts3->Alpha = ss3->Alpha;
    ts3->R = ss3->R;
    ts3->G = ss3->G;
    ts3->B = ss3->B;
    TextOffsetX = src.TextOffsetX;
    TextOffsetY = src.TextOffsetY;
    GaugeOffsetX = src.GaugeOffsetX;
    GaugeOffsetY = src.GaugeOffsetY;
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
                    dstH->GetElementRefIdx(i).operator=(   // 0x00592490, 0x00592430
                        srcH->Pages[i >> srcH->PageShift][srcH->PageMask & i]);
                    i++;
                } while (i < srcH->Count);
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

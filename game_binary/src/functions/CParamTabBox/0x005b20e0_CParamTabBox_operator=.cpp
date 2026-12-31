#include "CParamSize.h"
#include "CParamRGB.h"
#include "CXMLData.h"
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x005b20e0 CParamTabBox::operator= (MMOBUGS EQClasses.h:3580): copies src's screen-piece fields (written out, as
// CParamCombobox::operator= 0x005b1d10), the control's styles, TooltipReference, DrawTemplate, then TabBorderTemplate,
// PageBorderTemplate and Pages (resized, then each element assigned); returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "CParamTabBox.h"

#pragma optimize("t", on)
CParamTabBox& CParamTabBox::operator=(const CParamTabBox& src)   // 0x005b20e0
{
    CXMLData::operator=(src); // 0x005985b0
    Item = src.Item; // 0x00576140
    ScreenID = src.ScreenID; // 0x00576140
    Font = src.Font;
    RelativePosition = src.RelativePosition;
    const CParamPoint* ss1 = &src.Location;
    CParamPoint* ts1 = &Location;
    ts1->CXMLData::operator=(*ss1); // 0x005985b0
    ts1->X = ss1->X;
    ts1->Y = ss1->Y;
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
    SavedCursors = src.SavedCursors;   // 0x00592040
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    TabBorderTemplate = src.TabBorderTemplate;
    PageBorderTemplate = src.PageBorderTemplate;
    const ArrayClass2<int>* srcArr = &src.Pages;
    ArrayClass2<int>* dstArr = &Pages;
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
    return *this;
}
#pragma optimize("", on)

#include "CParamSize.h"
#include "CParamRGB.h"
#include "CXMLData.h"

// 0x005b1d10 CParamCombobox::operator= (MMOBUGS EQClasses.h:3122): copies src's screen-piece fields (written out: Location field by
// field, Size by CParamSize::operator= 0x005afce0, TextColor by CParamRGB::operator= 0x00598540, SavedCursors by
// ArrayClass2<CXMLSOMCursor>::operator= 0x00592040), the control's styles, TooltipReference, DrawTemplate, then Button, ListHeight and
// Choices (resized, then each string assigned); returns this
#include "CXStr.h"
#include "CXMLSOMCursor.h"

#pragma optimize("t", on)
#include "ArrayClass2.h"   // Choices (ArrayClass2<CXStr>::Assure 0x00578880) and SavedCursors (ArrayClass2<CXMLSOMCursor>::operator= 0x00592040)
#include "CParamCombobox.h"

CParamCombobox& CParamCombobox::operator=(const CParamCombobox& src)   // 0x005b1d10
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
    Button = src.Button;
    ListHeight = src.ListHeight;
    const ArrayClass2<CXStr>* srcArr = &src.Choices;
    ArrayClass2<CXStr>* dstArr = &Choices;
    if (dstArr != srcArr) {
        dstArr->Assure(0); // 0x00578880 (ArrayClass2<CXStr>::Assure)
        if (dstArr->Pages)
            dstArr->Count = 0;
        int srcCount = srcArr->Count;
        if (srcCount != 0) {
            dstArr->Assure(srcCount); // 0x00578880 (ArrayClass2<CXStr>::Assure)
            if (dstArr->Valid) {
                int i = 0;
                while (i < srcArr->Count) {
                    CXStr* srcElem = &srcArr->Pages[i >> srcArr->PageShift][i & srcArr->PageMask];
                    CXStr* dstElem = &dstArr->Pages[i >> dstArr->PageShift][i & dstArr->PageMask];
                    dstElem->operator=(*srcElem); // 0x00576140
                    i++;
                }
            }
            dstArr->Count = srcArr->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

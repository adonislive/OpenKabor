#include "CXMLData.h"

// 0x005affd0 CParamControl::operator= (Mac, MMOBUGS EQClasses.h:3138): copies src's screen-piece fields (CXMLData::operator= 0x005985b0 for the
// base, Location and TextColor; Size field by field; SavedCursors 0x00592040), then its styles, TooltipReference and DrawTemplate;
// returns this
#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"

#pragma optimize("t", on)
#include "CParamControl.h"
CParamControl& CParamControl::operator=(const CParamControl& src)   // 0x005affd0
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
    // Size field by field (CParamSize::operator= 0x005afce0 written out)
    const CParamSize* ss2 = &src.Size;
    CParamSize* ts2 = &Size;
    ts2->RefCount = ss2->RefCount;
    ts2->ClassIdx = ss2->ClassIdx;
    ts2->ItemIdx = ss2->ItemIdx;
    ts2->Unknown10 = ss2->Unknown10;
    ts2->ClassName = ss2->ClassName; // 0x00576140
    ts2->ItemName = ss2->ItemName; // 0x00576140
    Size.CX = src.Size.CX;
    Size.CY = src.Size.CY;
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
    const CParamRGB* ss3 = &src.TextColor;
    CParamRGB* ts3 = &TextColor;
    ts3->CXMLData::operator=(*ss3); // 0x005985b0
    ts3->Item = ss3->Item; // 0x00576140
    ts3->Alpha = ss3->Alpha;
    ts3->R = ss3->R;
    ts3->G = ss3->G;
    ts3->B = ss3->B;
    SavedCursors = src.SavedCursors;   // 0x00592040 (ArrayClass2.h, reached through CParamControl.h)
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    return *this;
}
#pragma optimize("", on)

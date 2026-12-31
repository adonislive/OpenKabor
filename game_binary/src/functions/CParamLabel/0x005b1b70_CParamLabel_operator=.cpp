#include "CXMLData.h"

// 0x005b1b70 CParamLabel::operator= (MMOBUGS EQClasses.h:3248): copies src's screen-piece fields (written out, as
// CParamInvSlot::operator= 0x005b16f0), the control's styles, TooltipReference, DrawTemplate, then EQType, NoWrap, AlignCenter,
// AlignRight; returns this
#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamLabel.h"

#pragma optimize("t", on)
CParamLabel& CParamLabel::operator=(const CParamLabel& src)   // 0x005b1b70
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
    const CParamSize* ss2 = &src.Size;
    CParamSize* ts2 = &Size;
    ts2->CXMLData::operator=(*ss2); // 0x005985b0
    ts2->CX = ss2->CX;
    ts2->CY = ss2->CY;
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
    SavedCursors = src.SavedCursors;   // 0x00592040
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;
    EQType = src.EQType;
    NoWrap = src.NoWrap;
    AlignCenter = src.AlignCenter;
    AlignRight = src.AlignRight;
    return *this;
}
#pragma optimize("", on)

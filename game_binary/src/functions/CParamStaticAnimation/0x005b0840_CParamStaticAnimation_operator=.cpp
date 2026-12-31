#include "CXMLData.h"

// 0x005b0840 CParamStaticAnimation::operator= (MMOBUGS EQClasses.h:3470): copies src's screen-piece fields (written out), then AutoDraw and
// Animation; returns this. CParamStaticFrame::operator= 0x005b0840 (MMOBUGS EQClasses.h:3486) is the same code, folded (below)

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamStaticAnimation.h"

#pragma optimize("t", on)
// (ArrayClass2.h above: Assure 0x00592130, GetElementRefIdx 0x00592490, CXMLSOMNode_resizeHashTable 0x00591cb0)
CParamStaticAnimation& CParamStaticAnimation::operator=(const CParamStaticAnimation& src)   // 0x005b0840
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
    AutoDraw = src.AutoDraw;
    Animation = src.Animation;
    return *this;
}

// The second function at 0x005b0840: XMLParamCopy 0x005b0160's case 0x12 (CParamStaticFrame) calls a distinct function
// here, CParamStaticFrame::operator= (its fields are CParamStaticAnimation's but +0xE0 FrameTemplate): the same code, folded
#include "CParamStaticFrame.h"
CParamStaticFrame& CParamStaticFrame::operator=(const CParamStaticFrame& src)   // the same code as CParamStaticAnimation's 0x005b0840, folded
                                                                               // (compiler_generated.txt fold line; 0x005b0840)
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
    AutoDraw = src.AutoDraw;
    FrameTemplate = src.FrameTemplate;
    return *this;
}
#pragma optimize("", on)

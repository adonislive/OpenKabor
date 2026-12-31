#include "CParamSize.h"
#include "CParamRGB.h"
#include "CParamClass.h"
// 0x005b0b80 CParamStaticHeader::operator= (Mac, MMOBUGS EQClasses.h:3502): copies src's screen-piece fields (Location and Size by
// CParamSize::operator= 0x005afce0), then AutoDraw, FrameTemplate, TextReference, its TextColor (field by field) and SavedCursors
// (resized, then each cursor's node assigned, 0x0058b990); returns this

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
#include "CParamStaticHeader.h"

#pragma optimize("t", on)
CParamStaticHeader& CParamStaticHeader::operator=(const CParamStaticHeader& src)   // 0x005b0b80
{
    CParamClass::operator=(src); // 0x005984f0
    ScreenID = src.ScreenID; // 0x00576140
    Font = src.Font;
    RelativePosition = src.RelativePosition;
    Location = src.Location; // 0x005afce0
    (Size = src.Size); // 0x005afce0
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
    (CParamScreenPiece::TextColor = src.CParamScreenPiece::TextColor); // 0x00598540
    CParamScreenPiece::SavedCursors.operator=(src.CParamScreenPiece::SavedCursors);   // 0x00592040
    AutoDraw = src.AutoDraw;
    FrameTemplate = src.FrameTemplate;
    TextReference = src.TextReference; // 0x00576140
    TextColor.RefCount = src.TextColor.RefCount;
    TextColor.ClassIdx = src.TextColor.ClassIdx;
    TextColor.ItemIdx = src.TextColor.ItemIdx;
    TextColor.Unknown10 = src.TextColor.Unknown10;
    TextColor.ClassName = src.TextColor.ClassName; // 0x00576140
    TextColor.ItemName = src.TextColor.ItemName; // 0x00576140
    TextColor.Item = src.TextColor.Item; // 0x00576140
    TextColor.Alpha = src.TextColor.Alpha;
    TextColor.R = src.TextColor.R;
    TextColor.G = src.TextColor.G;
    TextColor.B = src.TextColor.B;
    const ArrayClass2<CXMLSOMCursor>* srcH = &src.SavedCursors;
    ArrayClass2<CXMLSOMCursor>* dstH = &SavedCursors;
    if (dstH != srcH) {
        dstH->Assure(0);   // 0x00592130
        if (dstH->Pages) dstH->Count = 0;
        if (srcH->Count) {
            dstH->Assure(srcH->Count);   // 0x00592130
            if (dstH->Valid) {
                int i = 0;
                while (i < srcH->Count) {
                    int sShift = srcH->PageShift;
                    int sMask = srcH->PageMask;
                    CXMLSOMCursor* srcE = &srcH->Pages[i >> sShift][sMask & i];
                    int dShift = dstH->PageShift;
                    int dMask = dstH->PageMask;
                    CXMLSOMCursor* dstE = &dstH->Pages[i >> dShift][dMask & i];
                    dstE->Node = srcE->Node;   // 0x0058b990
                    dstE->ChildIdx = srcE->ChildIdx;
                    ++i;
                }
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

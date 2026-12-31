#include "CXMLData.h"

// 0x005afe00 CParamScreenPiece::operator= (Mac, MMOBUGS EQClasses.h:3358): copies src's fields: the CXMLData ones, Item, ScreenID, Font,
// RelativePosition, Location and Size (field by field), the anchors, Text, TextColor and SavedCursors (resized, then each cursor
// assigned); returns this
#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"

#pragma optimize("t", on)
#include "CParamScreenPiece.h"
CParamScreenPiece& CParamScreenPiece::operator=(const CParamScreenPiece& src)   // 0x005afe00
{
    RefCount = src.RefCount;
    ClassIdx = src.ClassIdx;
    ItemIdx = src.ItemIdx;
    Unknown10 = src.Unknown10;
    ClassName = src.ClassName; // 0x00576140
    ItemName = src.ItemName; // 0x00576140
    Item = src.Item; // 0x00576140
    ScreenID = src.ScreenID; // 0x00576140
    Font = src.Font;
    RelativePosition = src.RelativePosition;
    Location.RefCount = src.Location.RefCount;
    Location.ClassIdx = src.Location.ClassIdx;
    Location.ItemIdx = src.Location.ItemIdx;
    Location.Unknown10 = src.Location.Unknown10;
    Location.ClassName = src.Location.ClassName; // 0x00576140
    Location.ItemName = src.Location.ItemName; // 0x00576140
    Location.X = src.Location.X;
    Location.Y = src.Location.Y;
    Size.RefCount = src.Size.RefCount;
    Size.ClassIdx = src.Size.ClassIdx;
    Size.ItemIdx = src.Size.ItemIdx;
    Size.Unknown10 = src.Size.Unknown10;
    Size.ClassName = src.Size.ClassName; // 0x00576140
    Size.ItemName = src.Size.ItemName; // 0x00576140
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
    const CParamRGB* ss = &src.TextColor;
    CParamRGB* ts = &TextColor;
    ts->CXMLData::operator=(*ss); // 0x005985b0
    ts->Item = ss->Item; // 0x00576140
    ts->Alpha = ss->Alpha;
    ts->R = ss->R;
    ArrayClass2<CXMLSOMCursor>* srcH = const_cast<ArrayClass2<CXMLSOMCursor>*>(&src.SavedCursors);
    ts->G = ss->G;
    ts->B = ss->B;
    ArrayClass2<CXMLSOMCursor>* dstH = &SavedCursors;
    if (dstH != srcH) {
        dstH->CXMLSOMNode_resizeHashTable(0);
        int srcCount = srcH->Count;
        if (srcCount != 0) {
            dstH->Assure(srcCount);   // 0x00592130 (ArrayClass2.h)
            if (dstH->Valid) {
                int i = 0;
                while (i < srcH->Count) {
                    dstH->GetElementRefIdx(i).operator=(srcH->GetElementRefIdx(i));   // 0x00592490 (2), 0x00592430 (ArrayClass2.h, CXMLSOMCursor.h)
                    i++;
                }
            }
            dstH->Count = srcH->Count;
        }
    }
    return *this;
}
#pragma optimize("", on)

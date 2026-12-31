#include "CParamSize.h"
#include "CParamRGB.h"
#include "CParamClass.h"
// 0x005b0e30 CParamListbox::operator= (MMOBUGS EQClasses.h:3264): copies src's control fields (written out), then its Columns (resized,
// Assure 0x005c1720, then each column assigned), OwnerDraw and SavedCursors (Assure 0x00592130); returns this

#pragma optimize("t", on)

#include "CXStr.h"
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"   // the real template (object-equal; was a local declaration of it: 0x00592040, 0x00592130); the column array
#include "CParamListboxColumn.h"   // the column
#include "CParamListbox.h"

CParamListbox& CParamListbox::operator=(const CParamListbox& src)   // 0x005b0e30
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
    (TextColor = src.TextColor); // 0x00598540
    CParamScreenPiece::SavedCursors.operator=(src.CParamScreenPiece::SavedCursors);   // 0x00592040
    Style_VScroll = src.Style_VScroll;
    Style_HScroll = src.Style_HScroll;
    Style_Transparent = src.Style_Transparent;
    Style_Border = src.Style_Border;
    TooltipReference = src.TooltipReference; // 0x00576140
    DrawTemplate = src.DrawTemplate;

    const ArrayClass2<CParamListboxColumn>* srcItems = &src.Columns;
    ArrayClass2<CParamListboxColumn>* destItems = &Columns;
    if (destItems != srcItems) {
        destItems->Assure(0);   // 0x005c1720
        if (destItems->Pages != 0) {
            destItems->Count = 0;
        }
        if (srcItems->Count != 0) {
            destItems->Assure(srcItems->Count);   // 0x005c1720
            if (destItems->Valid != 0) {
                int idx = 0;
                if (srcItems->Count > 0) {
                    do {
                        CParamListboxColumn* srcElem = &srcItems->Pages[idx >> srcItems->PageShift][srcItems->PageMask & idx];
                        CParamListboxColumn* destElem = &destItems->Pages[idx >> destItems->PageShift][destItems->PageMask & idx];
                        destElem->operator=(*srcElem);
                        idx++;
                    } while (idx < srcItems->Count);
                }
            }
            destItems->Count = srcItems->Count;
        }
    }

    OwnerDraw = src.OwnerDraw;
    const ArrayClass2<CXMLSOMCursor>* srcHt = &src.SavedCursors;
    ArrayClass2<CXMLSOMCursor>* destHt = &SavedCursors;
    if (destHt != srcHt) {
        destHt->Assure(0);   // 0x00592130
        if (destHt->Pages != 0) {
            destHt->Count = 0;
        }
        if (srcHt->Count != 0) {
            destHt->Assure(srcHt->Count);   // 0x00592130
            if (destHt->Valid != 0 && srcHt->Count > 0) {
                int idx = 0;
                do {
                    CXMLSOMCursor* srcElem = &srcHt->Pages[idx >> srcHt->PageShift][srcHt->PageMask & idx];
                    CXMLSOMCursor* destElem = &destHt->Pages[idx >> destHt->PageShift][destHt->PageMask & idx];
                    destElem->operator=(*srcElem);   // 0x00592430
                    idx++;
                } while (idx < srcHt->Count);
            }
            destHt->Count = srcHt->Count;
        }
    }
    return *this;
}

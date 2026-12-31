#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
#include "CParamScreenPiece.h"   // the parameter's class
// 0x0057dbe0 CScreenPieceTemplate::CScreenPieceTemplate (Mac, MMOBUGS CScreenPieceTemplate(CParamScreenPiece*)): adds its type id 0xe
// to RuntimeTypes (ArrayClass2<int>::Assure 0x005706f0), then takes the screen piece's parameters: its index, item name, rect
// (GetRectFromParamPointSize 0x005971a0), font, anchors (their offsets only with AutoStretch), screen ID, text (TranslateString
// 0x0059cbf0) and text colour (GetD3DCOLOR 0x005971f0); with none, RelativePosition 1 and AutoStretch / XMLIndex 0

#include "Interlocked.h"

#pragma optimize("t", on)

void __cdecl operator delete(void* p);

#include "CXStr.h"
#include "CXRect.h"         // the real CXRect
#include "CSidlManager.h"   // GetRectFromParamPointSize 0x005971a0, GetD3DCOLOR 0x005971f0, TranslateString 0x0059cbf0

// Left on purpose (measured): this file defines the ctor on a local copy of CScreenPieceTemplate and of its
// ArrayClass2<int>, with CScreenPieceTemplate.h's field names. On the real class (CScreenPieceTemplate.h, virtual dtor) the
// file also emits ??_GCScreenPieceTemplate and ~ArrayClass2<int> as a 5-byte function that only goes on to an out-of-line Reset (the binary's
// 0x00580b70 is the 80-byte loop below), and the link places those three at 0x0057dde0..0x0057de05, over the dtor
// 0x0057de00: 0 of 4.
// Left on purpose: ArrayClass2_local -- see the note above.
struct ArrayClass2_local {   // ArrayClass2<int> (ArrayClass2.h) with its field names; kept for its dtor, see above
    int   PageSize;    // +0x00
    int   PageMask;    // +0x04
    int   PageShift;   // +0x08
    int** Pages;       // +0x0C
    int   Count;       // +0x10
    int   PageCount;   // +0x14
    char  Valid;       // +0x18

    ArrayClass2_local() {
        int zero = 0;
        PageSize = 1;
        PageShift = zero;
        do {
            PageSize <<= 1;
            PageShift++;
        } while (PageSize < 0x20);
        PageMask = PageSize - 1;
        Pages = 0;
        Count = zero;
        PageCount = zero;
        Valid = 1;
    }
    ~ArrayClass2_local() {   // pages counted by PageCount (+0x14), cleared Pages / PageCount / Count -- the binary's ~ArrayClass2<int> 0x00580b70 (only the unwind funclet calls it)
        int i = 0;
        if (PageCount > 0) {
            do {
                operator delete(Pages[i]);
                i++;
            } while (i < PageCount);
        }
        operator delete(Pages);
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
    void Assure(int n);  // 0x005706f0
};

struct CScreenPieceTemplate {   // CScreenPieceTemplate.h's layout and field names (renamed to its vtable's class: 0x5eacb0); kept on purpose, see above
    void*             vtable;              // +0x00  vtable 0x005eacb0
    ArrayClass2_local RuntimeTypes;        // +0x04
    CXStr             Item;                // +0x20
    int               XMLIndex;            // +0x24
    CXStr             ScreenID;            // +0x28
    int               Font;                // +0x2C
    char              RelativePosition;    // +0x30
    char              AutoStretch;         // +0x31
    char              TopAnchorToTop;      // +0x32
    char              BottomAnchorToTop;   // +0x33
    char              LeftAnchorToLeft;    // +0x34
    char              RightAnchorToLeft;   // +0x35
    char              pad36[2];
    int               TopAnchorOffset;     // +0x38
    int               BottomAnchorOffset;  // +0x3C
    int               LeftAnchorOffset;    // +0x40
    int               RightAnchorOffset;   // +0x44
    CXRect            Rect;                // +0x48
    CXStr             Text;                // +0x58
    int               TextColor;           // +0x5C

    CScreenPieceTemplate(CParamScreenPiece* controlData);   // 0x0057dbe0 (Mac: CScreenPieceTemplate(CParamScreenPiece*))
    ~CScreenPieceTemplate();
};

CScreenPieceTemplate::CScreenPieceTemplate(CParamScreenPiece* controlData)   // 0x0057dbe0
{
    int zero = 0;

    ArrayClass2_local* types = &RuntimeTypes;

    vtable = (void*)0x5eacb0;   // ??_7CScreenPieceTemplate (the local copy has no virtual, so the store is written out); ??_7CScreenPieceTemplate@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable

    int sz = types->Count;
    if (sz >= 0) {
        ((ArrayClass2<int>*)(types))->Assure(sz + 1);   // 0x005706f0
        if (types->Valid) {
            types->Count = sz + 1;
        }
        if (types->Valid) {
            types->Pages[sz >> types->PageShift][sz & types->PageMask] = 0xe;   // this class's id
        }
    }

    if (controlData == 0) {
        RelativePosition = 1;
        AutoStretch = zero;
        XMLIndex = zero;
    } else {
        XMLIndex = (controlData->ClassIdx << 16) | controlData->ItemIdx;
        Item = controlData->ItemName;

        int rectBuf[4];
        int* result = ((int* (__cdecl*)(int*, CParamPoint*, CParamSize*))&CSidlManager::GetRectFromParamPointSize)(rectBuf, &controlData->Location, &controlData->Size);   // 0x005971a0 (left on purpose: the static member called in this file's own int* form; Rect = GetRectFromParamPointSize(Location, Size) and a const CXRect& copy both change the code, measured)
        Rect.left = result[0];
        Rect.top = result[1];
        Rect.right = result[2];
        Rect.bottom = result[3];

        Font = controlData->Font;
        RelativePosition = controlData->RelativePosition;
        AutoStretch = controlData->AutoStretch;
        TopAnchorToTop = controlData->TopAnchorToTop;
        BottomAnchorToTop = controlData->BottomAnchorToTop;
        LeftAnchorToLeft = controlData->LeftAnchorToLeft;
        RightAnchorToLeft = controlData->RightAnchorToLeft;

        if (AutoStretch) {
            LeftAnchorOffset = controlData->LeftAnchorOffset;
            TopAnchorOffset = controlData->TopAnchorOffset;
            RightAnchorOffset = controlData->RightAnchorOffset;
            BottomAnchorOffset = controlData->BottomAnchorOffset;
        } else {
            LeftAnchorOffset = zero;
            RightAnchorOffset = zero;
            TopAnchorOffset = zero;
            BottomAnchorOffset = zero;
        }

        ScreenID = controlData->ScreenID;

        Text = CSidlManager::TranslateString(controlData->Text);   // 0x0059cbf0 (the definer's static member)

        TextColor = CSidlManager::GetD3DCOLOR(controlData->TextColor);   // 0x005971f0
    }
}

#pragma optimize("", on)

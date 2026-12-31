#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// 0x0057de00 CScreenPieceTemplate::~CScreenPieceTemplate (Mac, MMOBUGS ~CScreenPieceTemplate(); virtual): clears XMLIndex; the
// members' destructors (the strings, RuntimeTypes) run after it

#pragma optimize("t", on)

void __cdecl operator delete(void* p);

// Left on purpose: CScreenPieceTemplate is a local copy of CScreenPieceTemplate.h with its field names, because
// (1) the link-steering ctor overload below must be a member, which the header does not declare, and (2) RuntimeTypes'
// dtor is the holder's ??1ArrHolder_uic@@QAE@XZ that dedefine.txt redirects onto ~ArrayClass2<int>
// (0x00580b70). On the real class the file emits ~ArrayClass2<int> as a function that only goes on to an out-of-line Reset instead, which the link
// places over this dtor (measured on the ctor 0x0057dbe0 the same day: 0 of 4).
// Rect (+0x48) is held as its 16 bytes (measured): as CXRect.h's CXRect, the link-steering ctor below runs CXRect's default ctor
// (0x30 bytes, not 0x20) and the link gives 0 of 4. The other fields are the header's.

// RuntimeTypes (+0x04, ArrayClass2<int>): eqgame's unwind destroys it with ~ArrayClass2<int> 0x00580b70: its pages freed one by one,
// then the page table
struct ArrHolder_uic {
    int   PageSize;    // +0x00
    int   PageMask;    // +0x04
    int   PageShift;   // +0x08
    int** Pages;       // +0x0C
    int   Count;       // +0x10
    int   PageCount;   // +0x14
    char  Valid;       // +0x18
    ~ArrHolder_uic() {
        int i = 0;
        if (PageCount > 0) {
            do {
                operator delete(Pages[i]);
                i++;
            } while (i < PageCount);
        }
        int** ep = Pages;
        operator delete(ep);
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};

class CScreenPieceTemplate {   // CScreenPieceTemplate.h's layout and field names (vtable 0x005eacb0); kept on purpose, see above
public:
    ArrHolder_uic RuntimeTypes;   // +0x04 (ArrayClass2<int>)
    CXStr         Item;               // +0x20
    unsigned int  XMLIndex;           // +0x24
    CXStr         ScreenID;           // +0x28
    int           Font;               // +0x2C
    unsigned char RelativePosition;   // +0x30
    unsigned char AutoStretch;        // +0x31
    unsigned char TopAnchorToTop;     // +0x32
    unsigned char BottomAnchorToTop;  // +0x33
    unsigned char LeftAnchorToLeft;   // +0x34
    unsigned char RightAnchorToLeft;  // +0x35 (+0x36..+0x37: alignment)
    int           TopAnchorOffset;    // +0x38
    int           BottomAnchorOffset; // +0x3C
    int           LeftAnchorOffset;   // +0x40
    int           RightAnchorOffset;  // +0x44
    char          RectBytes[0x10];    // +0x48 Rect (a CXRect in the header): see the note above the class
    CXStr         Text;               // +0x58
    unsigned long TextColor;          // +0x5C
public:
    virtual ~CScreenPieceTemplate();
    explicit CScreenPieceTemplate(int);   // link-steering only, see its definition
};

// Link-steering item, NOT recovered source: an unreferenced ctor overload before the dtor, so VC6 emits the
// vtable and ??_G / ??_E right after it, ahead of the dtor, as eqgame has them; /OPT:REF drops it.
CScreenPieceTemplate::CScreenPieceTemplate(int) {}

// 0x0057de00 CScreenPieceTemplate::~CScreenPieceTemplate
CScreenPieceTemplate::~CScreenPieceTemplate()
{
    XMLIndex = 0;
}

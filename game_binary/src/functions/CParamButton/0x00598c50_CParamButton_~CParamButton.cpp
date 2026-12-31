class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
#define LINK_STEERING_CParamScreenPiece   // link-steering item, NOT recovered source: see CParamScreenPiece.h and the steering ctor below
// 0x00598c50 CParamButton::~CParamButton (Mac, MMOBUGS EQClasses.h:3076 ~CParamButton()): an empty body; the compiler destroys the
// members (SavedCursors, the decal size and offset, the sounds, the button draw template, the text, the radio group), then the bases:
//   CParamButton (vtable 0x5eb1cc) -> CParamControl (vtable 0x5eb1e4) -> CParamScreenPiece (vtable 0x5eb19c) -> CParamClass
//   (~CParamClass 0x00597850, called at the end).
// Source shape: the base chain is the real
// CParamControl.h / CParamScreenPiece.h
// and +0xF4 is the real CParamButtonDrawTemplate, so the EH unwind calls the real dtors, whose copies here
// are the binary's (~CParamControl 0x00598ab0, ~CParamScreenPiece 0x005987d0, ~CParamRGB 0x00597c00,
// ~CParamButtonDrawTemplate 0x00597c70). The main's shallower inlining is the inline budget: CollectionMem's 8-read knob
// (measured: 4 -> 544 B, 6 -> +0xF4's ~CParam still inlines, 8 -> the same bytes). +0x148 / +0x16c are destroyed as
// ~CParam (was the stand-in SubObjC4, whose copy stored the vtable as an immediate and so never folded with 0x005978e0); as
// CParamPoint / CParamSize their own inline dtors take ~CParamSize's budget before +0x50 (measured: +0x50 stays a call).

#include "CXStr.h"
#include "CXMLData.h"
#include "CXMLSOMCursor.h"

// CXStr pointer member: member-function FreeRep with this=&rep
// CXStrPtr in the default state, so its dtor's copy is the binary's ~CXStr 0x00402247
// Left on purpose (measured): CXStrPtr is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct CXStrPtr {
    int* rep;
    ~CXStrPtr() {
        if (rep) ((CXStr*)this)->FreeRep((int)(rep)); // 0x00575dc0
        rep = 0;
        (void)sizeof((delete[] (CXMLSOMCursor*)0, 0));   // no code (unevaluated): the first delete[] of CXMLSOMCursor, so the compiler-generated ??_ECXMLSOMCursor is made here in the default state -- the binary's 75 B 0x00402143 (made inside Reset below, under "t", it is 84 B)
    }
};

#pragma optimize("t", on)   // the real headers' inline dtors are made here, in the binary's /Ot form (as their ctor files)
#include "ArrayClass2.h"
// ArrayClass2<CXMLSOMCursor>::Reset 0x005922d0: the header's generic body as an explicit specialization (an ordinary inline
// function is made where it is written: here, under "t", the binary's 98 B; the generic template member is made at the end of
// the file instead)
template<> inline void ArrayClass2<CXMLSOMCursor>::Reset()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];   // 0x00402143 ??_ECXMLSOMCursor
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
#include "CParamControl.h"
#include "CParamButtonDrawTemplate.h"

// Collection at offset 0x190 (cleanupArrayCollection wraps body, size 0x20)
// Left on purpose: CollectionMem is this file's own CParamButton's SavedCursors (ArrayClass2<CXMLSOMCursor>) as an opaque member
// whose dtor is the 8-read dead-read knob that sets the main's inlining budget (see the head comment).
struct CollectionMem {
    char pad[0x20];
    ~CollectionMem() { int dk = pad[0] + pad[1] + pad[2] + pad[3] + pad[4] + pad[5] + pad[6] + pad[7];   // inline-cost knob (dead reads, DCE'd), first in the destruction order: the main's budget runs out before +0xF4's ~CParam
        ((ArrayClass2<CXMLSOMCursor>*)this)->Reset(); }   // 0x005922d0
};

// Left on purpose (measured, see the head comment): this file keeps its own declaration of CParamButton: its CXStr
// members are CXStrPtr, DecalOffset / DecalSize are their CParam parts and two ints each, the saved cursors are CollectionMem.
// Member names as CParamButton.h.
struct CParamButton : CParamControl {
    bool Style_Checkbox;                     // 0xe8
    CXStrPtr RadioGroup;                     // 0xec
    CXStrPtr Text;                           // 0xf0
    CParamButtonDrawTemplate ButtonDrawTemplate;   // 0xf4 (0x48) -> 0x13c
    CXStrPtr SoundPressed;                   // 0x13c
    CXStrPtr SoundUp;                        // 0x140
    CXStrPtr SoundFlyby;                     // 0x144
    CParam      DecalOffset;                 // 0x148: the CParamPoint's CParam part (0x1c): was SubObjC4; the binary destroys it as ~CParam (unwind -> 0x005978e0)
    int         DecalOffsetX, DecalOffsetY;  // 0x164: its two ints (CParamPoint's X / Y) -> 0x16c
    CParam      DecalSize;                   // 0x16c: the CParamSize's CParam part (0x1c)
    int         DecalSizeCX, DecalSizeCY;    // 0x188: its two ints (CParamSize's CX / CY) -> 0x190
    CollectionMem SavedCursors;              // 0x190 (0x20) -> 0x1b0
    virtual ~CParamButton();
    virtual int  GetStreamSize();             // 0x005bbe50 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005bbee0 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005bbf90 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005bc040 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005bc550 slot 5
};

// Link-steering item, NOT recovered source: unreferenced helper(s) defined BEFORE
// ~CParamButton, inside its "t" region, calling base dtors out of line, so VC6 emits their copies ahead of ~CParamButton as in
// eqgame (0x005987b0..0x00598c30); /OPT:REF drops the helper itself.
#pragma inline_depth()
// the CParamScreenPiece pair (eqgame: ??_GCParamScreenPiece 0x005987b0 before ~CParamScreenPiece 0x005987d0): a guarded ctor overload
// (CParamScreenPiece.h, LINK_STEERING_CParamScreenPiece) references the vtable first, so ??_G comes ahead of the dtor
CParamScreenPiece::CParamScreenPiece(int) {}
// (class B rows 0x00598930 / 0x00598a90): eqgame has ~CParamStaticAnimation then its ??_G here. Its dtor is
// implicit (made where first referenced, so at the default depth: helper _3), and never stores its own vptr, so only the
// inlined copy ctor's vptr store (helper _4) makes VC6 emit the vtable and ??_G, after the dtor.
#define LINK_STEERING_CParamStaticAnimation   // link-steering item, NOT recovered source: see CParamStaticAnimation.h
#include "CParamStaticAnimation.h"
void tu_context_00598c50_3(CParamStaticAnimation* a) { a->CParamStaticAnimation::~CParamStaticAnimation(); }   // Link-steering item, NOT recovered source
CParamStaticAnimation::CParamStaticAnimation(int) {}   // Link-steering item, NOT recovered source: its vptr store brings the vtable + ??_G after the dtor
#pragma inline_depth(0)
void tu_context_00598c50_2(CParamControl* c) { c->CParamControl::~CParamControl(); }
#pragma inline_depth()
// 0x00598c50
CParamButton::~CParamButton() {}
// (class B rows 0x00598e90 / 0x00599020): eqgame has ~CParamScreen then its ??_G after ??_GCParamButton.
// ~CParamScreen stores its own vptr first, so the dtor helper alone brings the vtable and ??_G after the dtor.
#include "CParamScreen.h"
#pragma inline_depth(0)
void tu_context_00598c50_5(CParamScreen* s) { s->CParamScreen::~CParamScreen(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()

#pragma optimize("", on)

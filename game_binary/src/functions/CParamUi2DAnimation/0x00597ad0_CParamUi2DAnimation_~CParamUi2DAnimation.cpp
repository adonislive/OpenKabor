class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x00597ad0 CParamUi2DAnimation::~CParamUi2DAnimation (Mac, MMOBUGS EQClasses.h:3612 ~CParamUi2DAnimation()): an empty body; the
// compiler destroys SavedCursors (+0x48) and Frames (+0x2c, each page of frames through their first virtual), then the CParamClass base

#pragma optimize("t", on)

#include "CXStr.h"

// CXMLData: the base-most class (its out-of-line dtor 0x005c19d0)
#include "CXMLData.h"

#include "CParamClass.h"   // the real base chain CParamClass -> CParam -> CXMLData (the original's unwind states 0 / 2 call ~CParamClass 0x00597850 / ~CParam 0x005978e0)

// the +0x48 array's element: the real CXMLSOMCursor (was the stand-in struct Elem8, whose ??1Elem8 has no definer)
#include "CXMLSOMCursor.h"

// the page table of the +0x48 ArrayClass2<CXMLSOMCursor> (its +0x0C..+0x14), with ArrayClass2<T>::Reset's body as its dtor
// Left on purpose: ContainerA is the page-table part (Pages, Count, PageCount) of one of this class's ArrayClass2 members, a
// destructible sub-object here (its dtor is the array's Reset); ArrayClass2.h has no class for that part (see the note on the array).
struct ContainerA {
    CXMLSOMCursor** Pages;   // +0x0C (0x54)
    int Count;               // +0x10 (0x58)
    int PageCount;           // +0x14 (0x5c)
    ~ContainerA() {
        for (int i = 0; i < PageCount; i++) {
            CXMLSOMCursor* e = Pages[i];
            if (e)
                delete[] e;
        }
        delete Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};
struct ContA_7ad0 {   // the ArrayClass2<CXMLSOMCursor> at +0x48 with ArrayClass2.h's fields (see the note above ContB_7ad0)
    int PageSize;          // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    ContainerA PageTable;  // +0x0C Pages / Count / PageCount
    bool Valid;            // +0x18
};

// the +0x2c array's element (a CParamFrame): each page is freed through its first virtual
struct ItemB { virtual void Destroy(int) = 0; };

// the page table of the +0x2c ArrayClass2<CParamFrame> (its +0x0C..+0x14), with ArrayClass2<T>::Reset's body as its dtor:
// a virtual call per page, then the table
// Left on purpose: ContainerB is the page-table part (Pages, Count, PageCount) of one of this class's ArrayClass2 members, a
// destructible sub-object here (its dtor is the array's Reset); ArrayClass2.h has no class for that part (see the note on the array).
struct ContainerB {
    ItemB** Pages;     // +0x0C (0x38)
    int Count;         // +0x10 (0x3c)
    int PageCount;     // +0x14 (0x40)
    ~ContainerB() {
        for (int j = 0; j < PageCount; j++) {
            ItemB* p = Pages[j];
            if (p)
                p->Destroy(3);
        }
        delete Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};

// Left on purpose (measured): ContB_7ad0 is the ArrayClass2<CParamFrame> at +0x2c with ArrayClass2.h's fields, under the link
// name of its unwind dtor copy (??1ContB_7ad0 -> 0x005c16d0: compiler_generated.txt, name_va.txt, dedefine.txt). The page loop sits one
// inline level below the array's dtor, in its page table's dtor (as ~ArrayClass2() { Reset(); }). As ArrayClass2<CParamFrame> itself
// this object makes a 5-byte ~ArrayClass2<CParamFrame> and a 0x39-byte out-of-line Reset instead of eqgame's one 0x50-byte copy.
// ContA_7ad0 (above) is the cursor array at +0x48 in the same form: as ArrayClass2<CXMLSOMCursor> itself this object makes its
// ??_ECXMLSOMCursor copy at another place in its section order.
struct ContB_7ad0 {
    int PageSize;          // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    ContainerB PageTable;  // +0x0C Pages / Count / PageCount
    bool Valid;            // +0x18
};

// vtable 0x5eb0dc; the frames array at +0x2c, the cursor array at +0x48
// Left on purpose: this file keeps its own declaration of CParamUi2DAnimation: its two arrays are ContB_7ad0 / ContA_7ad0
// (see their note), which CParamUi2DAnimation.h's ArrayClass2 members do not give. Member names as CParamUi2DAnimation.h.
struct CParamUi2DAnimation : public CParamClass {   // 0x00597ad0
    bool Cycle, Grid, Vertical;       // +0x20, +0x21, +0x22
    int CellWidth, CellHeight;        // +0x24, +0x28
    ContB_7ad0 Frames;                // 0x2c ArrayClass2<CParamFrame>; eqgame's unwind entry 1 destroys it with 0x005c16d0
    ContA_7ad0 SavedCursors;          // 0x48 ArrayClass2<CXMLSOMCursor>
    virtual ~CParamUi2DAnimation();
    virtual int  GetStreamSize();             // 0x005b4390 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005b43f0 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005b44e0 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005b45b0 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005b4940 slot 5
};

CParamUi2DAnimation::~CParamUi2DAnimation() {}   // 0x00597ad0

//: eqgame's run after ??_GCParamUi2DAnimation holds the pick-any copies
// ??1CParamRGB 0x00597c00, ??1 / ??_G CParamButtonDrawTemplate 0x00597c70 / 0x00597ce0, CParamFrameTemplate
// 0x00597d00 / 0x00597d70, CParamScrollbarDrawTemplate 0x00597d90 / 0x00597f50, CParamWindowDrawTemplate
// 0x00597f70 / 0x005981b0. The helpers below are never called (/OPT:REF drops them); VC6 compiles the copies each
// one references right after it, so this object emits them in eqgame's order and, loading before the other
// emitters, is the one the link keeps. The headers come after the class so ??_GCParamUi2DAnimation stays first.
// Helpers _3 / _5 copy-construct: ~CParamButtonDrawTemplate / ~CParamFrameTemplate never store their own vptr, so
// only the inlined copy ctor's vptr store makes VC6 emit those vtables and their ??_G here.
#include "CParamRGB.h"
#include "CParamWindowDrawTemplate.h"
#pragma inline_depth(0)
void tu_context_00597ad0_1(CParamRGB* p) { p->CParamRGB::~CParamRGB(); }   // Link-steering item, NOT recovered source
void tu_context_00597ad0_2(CParamButtonDrawTemplate* p) { p->CParamButtonDrawTemplate::~CParamButtonDrawTemplate(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
CParamButtonDrawTemplate* tu_context_00597ad0_3(const CParamButtonDrawTemplate* p) { return new CParamButtonDrawTemplate(*p); }   // Link-steering item, NOT recovered source
#pragma inline_depth(0)
void tu_context_00597ad0_4(CParamFrameTemplate* p) { p->CParamFrameTemplate::~CParamFrameTemplate(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
CParamFrameTemplate* tu_context_00597ad0_5(const CParamFrameTemplate* p) { return new CParamFrameTemplate(*p); }   // Link-steering item, NOT recovered source
#pragma inline_depth(0)
void tu_context_00597ad0_6(CParamScrollbarDrawTemplate* p) { p->CParamScrollbarDrawTemplate::~CParamScrollbarDrawTemplate(); }   // Link-steering item, NOT recovered source
void tu_context_00597ad0_7(CParamWindowDrawTemplate* p) { p->CParamWindowDrawTemplate::~CParamWindowDrawTemplate(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()

#pragma optimize("", on)

class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x00597910 CParamFrame::~CParamFrame (Mac, MMOBUGS EQClasses.h:3171 ~CParamFrame()): an empty body; the compiler destroys its
// members (SavedCursors, the Specular / Shading arrays, Hotspot, Size, Location, Texture), then the CParamClass base
// The two ArrayClass2<CParamRGB> members are ContA_7910 / ContB_7910: see the note above them.


#include "CXStr.h"
#include "CXMLData.h"
#include "CXMLSOMCursor.h"   // ~CXMLSOMCursor 0x0040218e; delete[] of it calls the compiler-generated ??_ECXMLSOMCursor 0x00402143


// Source shape: each page of the RGB arrays is freed by a virtual call (slot 0) with 3, not by a delete (which passes 1), as
// eqgame's code does
struct PolyA { virtual void vfree(int); };
struct PolyB { virtual void vfree(int); };

// Link-steering item, NOT recovered source: never called; its delete[] of a cursor page makes this object emit
// ??_ECXMLSOMCursor (0x00402143) here, as before (the +0xcc array is the real ArrayClass2<CXMLSOMCursor>, its Reset inline); without it
// the object has no copy of it.
// Left on purpose: CursorPage_7910 is the link-steering helper described above (measured): a CXMLSOMCursor page.
struct CursorPage_7910 {
    CXMLSOMCursor* Page;
    void Free() { delete[] Page; }   // 0x00402143 ??_ECXMLSOMCursor
};

// Left on purpose: ArrayPolyA is the page-table part (Pages, Count, PageCount) of one of this class's ArrayClass2 members, a
// destructible sub-object here (its dtor is the array's Reset); ArrayClass2.h has no class for that part (see the note on the array).
struct ArrayPolyA {   // the page table of an ArrayClass2<CParamRGB> (its +0x0C..+0x14), with ArrayClass2<T>::Reset's body as its dtor
    PolyA** Pages;   // +0x0C
    int Count;        // +0x10
    int PageCount;    // +0x14
    ~ArrayPolyA() {
        for (int i = 0; i < PageCount; i++) {
            PolyA* w = Pages[i];
            if (w) w->vfree(3);
        }
        PolyA** p = Pages;
        ::operator delete(p);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};
// Left on purpose: ArrayPolyB is the page-table part (Pages, Count, PageCount) of one of this class's ArrayClass2 members, a
// destructible sub-object here (its dtor is the array's Reset); ArrayClass2.h has no class for that part (see the note on the array).
struct ArrayPolyB {   // the page table of an ArrayClass2<CParamRGB> (its +0x0C..+0x14), with ArrayClass2<T>::Reset's body as its dtor
    PolyB** Pages;   // +0x0C
    int Count;        // +0x10
    int PageCount;    // +0x14
    ~ArrayPolyB() {
        for (int i = 0; i < PageCount; i++) {
            PolyB* w = Pages[i];
            if (w) w->vfree(3);
        }
        PolyB** p = Pages;
        ::operator delete(p);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};

#pragma optimize("t", on)   // the real headers' inline dtors are made here, in the binary's /Ot form, as their ctor files
#include "CParamClass.h"
#include "CParamPoint.h"
#include "CParamSize.h"
#include "ArrayClass2.h"
#pragma optimize("", on)

// Left on purpose (measured): ContA_7910 / ContB_7910 are the ArrayClass2<CParamRGB> members at +0x94 / +0xb0 with ArrayClass2.h's
// fields, under the link names of their unwind dtor copies (??1ContA_7910 / ??1ContB_7910 -> 0x005c16d0: compiler_generated.txt, name_va.txt,
// dedefine.txt). The page loop sits one inline level below the array's dtor, in its page table's dtor (as ~ArrayClass2() { Reset(); }).
// As ArrayClass2<CParamRGB> itself the dtor copy is a 5-byte jump to an out-of-line Reset (0x39 bytes) instead of eqgame's 0x50-byte
// copy; with the loop in the array's own dtor (no inner level) the copy is 0x39 bytes.
struct ContA_7910 {
    int PageSize;          // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    ArrayPolyA PageTable;  // +0x0C Pages / Count / PageCount
    bool Valid;            // +0x18
};
struct ContB_7910 {
    int PageSize;          // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    ArrayPolyB PageTable;  // +0x0C Pages / Count / PageCount
    bool Valid;            // +0x18
};

// Left on purpose: this file keeps its own declaration of CParamFrame: its two RGB arrays are ContA_7910 / ContB_7910
// (see their note), which CParamFrame.h's ArrayClass2<CParamRGB> members do not give. Member names as CParamFrame.h.
struct CParamFrame : CParamClass {   // was the local name DerivedCleanup -- 0x00597910 is ~CParamFrame (vtable 0x005eb064; the ctor 0x005b31e0 and the vector deleting dtor 0x0059d8f0 reference ??1CParamFrame@@UAE@XZ); base and point / size members as the ctor file 0x005b31e0 (was : Middle with EmbedA / EmbedB / EmbedC)
    CXStr Texture;           // +0x20
    CParamPoint Location;    // +0x24
    CParamSize Size;         // +0x48
    CParamPoint Hotspot;     // +0x6c
    int Duration;            // +0x90
    ContA_7910 Shading;      // +0x94 ArrayClass2<CParamRGB>; eqgame's unwind entry 5 destroys it with 0x005c16d0
    ContB_7910 Specular;     // +0xb0 ArrayClass2<CParamRGB>; eqgame's unwind entry 6 destroys it with 0x005c16d0
    ArrayClass2<CXMLSOMCursor> SavedCursors;   // +0xcc (ArrayClass2.h's dtor and Reset inline, as eqgame)
    virtual ~CParamFrame();
    virtual int  GetStreamSize();             // 0x005b3350 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005b3420 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005b3530 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005b3640 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005b3d10 slot 5
};

typedef char chk_E_24[sizeof(CParamPoint) == 0x24 ? 1 : -1];
typedef char chk_D_e8[sizeof(CParamFrame) == 0xe8 ? 1 : -1];
typedef char chk_a0[(int)((char*)&((CParamFrame*)0)->Shading.PageTable - (char*)0) == 0xa0 ? 1 : -1];


#pragma optimize("t", on)
// Link-steering item, NOT recovered source: an unreferenced helper defined BEFORE
// ~CParamFrame, inside its "t" region, that calls the base dtors out of line, so VC6 emits ??1CParamClass / ??_ECParamClass /
// ??1CParam / ??_ECParam here, ahead of ~CParamFrame as in eqgame (0x00597850..0x005978f0); /OPT:REF drops the helper itself.
#pragma inline_depth(0)
void tu_context_00597910_1(CParamClass* a) { a->CParamClass::~CParamClass(); }
#pragma inline_depth()
CParamFrame::~CParamFrame() {}   // 0x00597910
#pragma optimize("", on)

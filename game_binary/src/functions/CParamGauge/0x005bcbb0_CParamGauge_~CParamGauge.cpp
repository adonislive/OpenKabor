class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005bcbb0 CParamGauge::~CParamGauge (Mac, MMOBUGS EQClasses.h:3202): destroys SavedCursors (each page, then the page array),
// LinesFillTint, FillTint and GaugeDrawTemplate, then the CParamControl base. The base chain is the real CParamControl.h, so the EH
// unwind calls the real dtors, whose copies here are the binary's; +0x124 / +0x158 are the real CParamRGB; +0xE8 is the file's own
// CParamGaugeDrawTemplate and +0x198 the file's PagedArrayGC (see their notes). The main's inlining is the inline budget:
// ~PagedArrayGC's dead-read knob, 2 reads (1 / none: ??_ECXMLSOMCursor 0x00402143 inlines into the +0x198 loop).

#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr 0x00402247 / copy ctor 0x0040221d take the binary's /Os forms
#include "CXMLData.h"
#include "CXMLSOMCursor.h"   // ~CXMLSOMCursor 0x0040218e; delete[] of it calls the compiler-generated ??_ECXMLSOMCursor 0x00402143

struct Element_gc {
    void HandleMenuSelection(int flag);
};

// Written in the default state (it is always inlined, no copy of its own): its delete[] is the file's first of CXMLSOMCursor, so
// the compiler-generated ??_ECXMLSOMCursor is made here, in the binary's /Os form (75 B 0x00402143; under "t" it is 84 B).
// Left on purpose: PagedArrayGC is this file's own CParamGauge's SavedCursors (ArrayClass2<CXMLSOMCursor>) in this local form (the R7
// route, see the class's note), for the ??_ECXMLSOMCursor placement described above.
struct PagedArrayGC {
    int PageSize;
    int PageMask;
    int PageShift;
    Element_gc** Pages;
    int Count;
    int PageCount;
    char Valid;
    void Reset() {   // ArrayClass2<T>::Reset's body (pages +0x0C, page count +0x14)
        int i = 0;
        if (PageCount > 0) {
            do {
                Element_gc* e = Pages[i];
                if (e) delete[] (CXMLSOMCursor*)e;   // 0x00402143 ??_ECXMLSOMCursor
                i++;
            } while (i < PageCount);
        }
        void* arr = Pages;
        ::operator delete(arr);  // 0x005c63b3
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
    ~PagedArrayGC() { int dk = ((char*)this)[0] + ((char*)this)[1]; Reset(); }   // as ~ArrayClass2() { Reset(); }: the member's destruction (state 3 at the loop, as the original); the dead reads are the inline-cost knob (DCE'd), see the head comment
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

// The member at +0xE8: CParamGaugeDrawTemplate.h's class as written there (same virtuals in the same order, so a vtable copy made
// here equals the header's), with the dtor (0x005b5390) inline here (the header declares it out of line, which the main cannot inline). Its
// out-of-line copy (the EH unwind's target) is a pick-any ??1CParamGaugeDrawTemplate; the ordinary definer 0x005b5390
// wins by name, so the address has one copy.
// Left on purpose (measured): this file's own CParamGaugeDrawTemplate, with the members it uses named as CParamGaugeDrawTemplate.h; with CParamGaugeDrawTemplate.h in its place the object's first code section is 464 bytes, not 480.
class CParamGaugeDrawTemplate : public CParamClass {   // vtable 0x005eb96c
public:
    virtual int  GetStreamSize();                      // 0x005b5400
    CParamGaugeDrawTemplate();                         // 0x005b5300
    // ~CParamGaugeDrawTemplate 0x005b5390: implicit here (virtual through CParamClass)
    virtual void ReadFromStream(CMemoryStream&);                // 0x005b5410
    virtual void WriteToStream(CMemoryStream&);                 // 0x005b5490
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);                // 0x005b5510
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);                 // 0x005b56b0
    int   Background;                 // +0x20 (CParamGaugeDrawTemplate.h's fields)
    int   Fill;                       // +0x24
    int   Lines;                      // +0x28
    int   LinesFill;                  // +0x2C
    int   EndCapRight;                // +0x30
    int   EndCapLeft;                 // +0x34
};

// Left on purpose: this file keeps its own declaration of CParamGauge: its +0xE8 member is the local
// CParamGaugeDrawTemplate above and its saved cursors PagedArrayGC (see the head comment). Member names as CParamGauge.h.
struct CParamGauge : CParamControl {  // members as the ctor file 0x005bca90
    CParamGaugeDrawTemplate GaugeDrawTemplate;   // +0xe8 (0x38) -> ~CParamGaugeDrawTemplate 0x005b5390
    int EQType;                          // +0x120
    CParamRGB FillTint;                  // +0x124 (0x30) -> 0x00597c00
    bool DrawLinesFill;                  // +0x154
    CParamRGB LinesFillTint;             // +0x158 (0x30) -> 0x00597c00
    int TextOffsetX, TextOffsetY, GaugeOffsetX, GaugeOffsetY;   // +0x188..+0x197
    PagedArrayGC SavedCursors;           // +0x198
    virtual ~CParamGauge();
    virtual int  GetStreamSize();             // 0x005bcd90 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005bcdd0 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005bce90 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005bcf50 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005bd470 slot 5
};

// 0x005bcbb0
CParamGauge::~CParamGauge()
{
}

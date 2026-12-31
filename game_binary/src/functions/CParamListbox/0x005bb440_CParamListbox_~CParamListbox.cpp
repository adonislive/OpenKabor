class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
// 0x005bb440 CParamListbox::~CParamListbox (Mac, MMOBUGS EQClasses.h:3266): destroys SavedCursors and Columns (each page, then the
// page array), then the CParamControl base (vtables 0x005eb9fc CParamListbox, 0x005eb1e4 CParamControl, 0x005eb19c CParamScreenPiece,
// 0x005eb0ac CParamClass, then CParam's). Each array loop has its own EH state (operator delete may throw). The base chain is the real
// CParamControl.h, so the EH unwind calls the real dtors, whose copies here are the binary's; the Listbox-level members stay the file's
// (ContF4_b440, ContItems_b440: see the note above them). The main's inlining is the inline budget: LBArrItems' dead-read knob, 5 reads
// (10: the base ~CParamClass 0x00597850 stays a call).
#include "CXStr.h"
#include "CXMLData.h"
#include "CXMLSOMCursor.h"

// the page table of the +0x108 ArrayClass2<CXMLSOMCursor> (its +0x0C..+0x14, at 0x114) - inline loop dtor, destroyArrayElements + delete
// per element. Written in the default state (it is always inlined, no copy of its own): its delete[] is the file's first of CXMLSOMCursor,
// so the compiler-generated ??_ECXMLSOMCursor is made here, in the binary's /Os form (75 B 0x00402143; made inside Reset under "t" it is 84 B).
// Left on purpose: LBArrItems is the page-table part (Pages, Count, PageCount) of one of this class's ArrayClass2 members, a
// destructible sub-object here (its dtor is the array's Reset); ArrayClass2.h has no class for that part (see the note on the array).
struct LBArrItems {
    CXMLSOMCursor** Pages;     // +0x0C (0x114)
    int Count;       // +0x10 (0x118)
    int PageCount;   // +0x14 (0x11c)
    ~LBArrItems() {
        int dk = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4];   // inline-cost knob (dead reads, DCE'd): the main's inline budget, see the head comment
        int i = 0;
        if (PageCount > 0) {
            do {
                CXMLSOMCursor* elem = Pages[i];
                delete[] elem;   // ??_M 0x005c64b0 + ~CXMLSOMCursor 0x0040218e + operator delete 0x005c63b3 (the vector delete inlined here)
                i++;
            } while (i < PageCount);
        }
        CXMLSOMCursor** a = Pages;
        ::operator delete(a);  // 0x005c63b3
        Pages = 0; PageCount = 0; Count = 0;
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
#include "CParamListboxColumn.h"   // the column (its vector deleting dtor 0x005c1950 in vtable slot 0)

// the page table of the +0xe8 ArrayClass2<CParamListboxColumn> (its +0x0C..+0x14, at 0xf4) - inline loop dtor, virtual call per element
// Left on purpose: LBArrPaged is the page-table part (Pages, Count, PageCount) of one of this class's ArrayClass2 members, a
// destructible sub-object here (its dtor is the array's Reset); ArrayClass2.h has no class for that part (see the note on the array).
struct LBArrPaged {
    CParamListboxColumn** Pages;  // +0x0C (0xf4)
    int Count;         // +0x10 (0xf8)
    int PageCount;     // +0x14 (0xfc)
    ~LBArrPaged() {
        int j = 0;
        if (PageCount > 0) {
            do {
                CParamListboxColumn* p = Pages[j];
                delete[] p;   // vtable slot 0: the vector deleting dtor 0x005c1950 (flag 3)
                j++;
            } while (j < PageCount);
        }
        CParamListboxColumn** a = Pages;
        ::operator delete(a);  // 0x005c63b3
        Pages = 0; PageCount = 0; Count = 0;
    }
};

// Left on purpose (measured): ContF4_b440 is CParamListbox.h's ArrayClass2<CParamListboxColumn> Columns with ArrayClass2.h's
// fields, under the link name of its unwind dtor copy (??1ContF4_b440 -> 0x005c16d0: compiler_generated.txt, name_va.txt, dedefine.txt);
// ContItems_b440 is SavedCursors, the ArrayClass2<CXMLSOMCursor>, in the same form. Each page loop sits one inline level below its array's
// dtor, in the page table's dtor (as ~ArrayClass2() { Reset(); }). ~CParamListbox is 0x1D0 bytes; with Columns as ArrayClass2<CParamListboxColumn>
// itself it is 0x1C0, and with SavedCursors as ArrayClass2<CXMLSOMCursor> itself 0x1F0.
struct ContF4_b440 {
    int PageSize;          // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    LBArrPaged PageTable;  // +0x0C Pages / Count / PageCount
    bool Valid;            // +0x18
};
// Left on purpose: ContItems_b440 is CParamListbox.h's ArrayClass2<CXMLSOMCursor> SavedCursors (+0x108) in this file's own form, with
// the destructible page-table part LBArrItems, as ContF4_b440 above (see its measured note).
struct ContItems_b440 {
    int PageSize;          // +0x00
    int PageMask;          // +0x04
    int PageShift;         // +0x08
    LBArrItems PageTable;  // +0x0C Pages / Count / PageCount
    bool Valid;            // +0x18
};

// Left on purpose: this file keeps its own declaration of CParamListbox for the two arrays above (see their note).
struct CParamListbox : CParamControl {  // CParamListbox.h's members, with the arrays above
    ContF4_b440 Columns;          // 0xe8 ArrayClass2<CParamListboxColumn>; its unwind dtor 0x005c16d0
    bool OwnerDraw;                 // 0x104 (the ctor sets 0)
    ContItems_b440 SavedCursors;       // 0x108 ArrayClass2<CXMLSOMCursor>; state 1
    virtual ~CParamListbox();
    virtual int  GetStreamSize();             // 0x005bb610 slot 1 (the vtable emitted here holds eqgame's overrides)
    virtual void ReadFromStream(CMemoryStream&);       // 0x005bb680 slot 2
    virtual void WriteToStream(CMemoryStream&);        // 0x005bb730 slot 3
    virtual bool ReadFromXMLSOM(CXMLSOMDocument&);       // 0x005bb7c0 slot 4
    virtual bool WriteToXMLSOM(CXMLSOMDocument&);        // 0x005bbae0 slot 5
};

// 0x005bb440 CParamListbox::~CParamListbox
CParamListbox::~CParamListbox() {}

#pragma optimize("", on)

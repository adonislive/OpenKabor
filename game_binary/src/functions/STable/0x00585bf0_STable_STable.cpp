// 0x00585bf0 STable::STable (MMOBUGS STable()): the 0x3C-byte table element's constructor: its rows array (cont, pages of 32, empty) and
// its two empty strings; ParseSTMLTable 0x00584540's new STable[] passes it to the vector constructor iterator. Split out of
// STempTable/0x00585b20_STempTable_~STempTable.cpp, its body unchanged.
// (CStml tables cluster, owner of the de-define row 0x00585c30): the members as ~STable 0x00585c30 tears them down
// and as 0x00584540 declares them (ContArr cont +0x00, CXStrF28 e4 +0x1c, CXStrF c8 +0x38; unwind states 1 / 0 / -1) -- was
// PagedArray_5bf0 pa (with e4's rep as field_1c) + Trailing_5bf0 tail (gap[6] + field_38 = c8's rep); the ctor's stores unchanged.
#include "CXStr.h"
struct CXStrF28 {   // 0x00584540's CXStrF28: a CXStr at offset 0 inside a 28-byte aggregate
    int rep;
    int pad[6];
    CXStrF28() { rep = 0; }
    ~CXStrF28() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; }   // 0x00575dc0
};
struct CXStrF {   // 0x00584540's CXStrF
    int rep;
    CXStrF() { rep = 0; }
    ~CXStrF() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; }   // 0x00575dc0
};
// Link-steering item, NOT recovered source: never called (/OPT:REF drops it). ~STable's unwind funclet for e4
// jumps to ??1CXStrF28 (0x00402247, the /Os ~CXStr form, as 0x00584540 makes it); this default-state helper makes that out-of-line
// copy here in the /Os form before the "t" region below.
void tu_context_00585bf0_1(CXStrF28* p) { p->CXStrF28::~CXStrF28(); }   // Link-steering item, NOT recovered source
#pragma optimize("t", on)
// Left on purpose: ContArr is ArrayClass2<ArrayClass2<STableCell> > (ArrayClass2.h's ctor and Reset, written out as ParseSTMLTable 0x00584540
// writes them) and HT_5ab670 its page element ArrayClass2<STableCell>, under the names their dtors' link names carry: ??1ContArr@@QAE@XZ
// (0x00589950, made by ParseSTMLTable, compiler_generated.txt) and ??1HT_5ab670@@QAE@XZ (0x0058a5a0, name_va.txt). The out-of-line ~STable
// below tears cont down through them.
struct HT_5ab670 { char pad[0x1c]; ~HT_5ab670(); };   // the 0x1c-byte page element: dtor 0x0058a5a0 (??1HT_5ab670@@QAE@XZ)
struct ContArr {   // 0x00584540's ContArr (: SoeArr there), the fields at SoeArr's offsets
    int PageSize;        // +0
    int PageMask;            // +4
    int PageShift;           // +8
    HT_5ab670** Pages;     // +0xc
    int Count;             // +0x10
    int PageCount;         // +0x14
    char Valid;          // +0x18
    ContArr() {
        PageSize = 1;
        PageShift = 0;
        do {
            PageSize <<= 1;
            PageShift++;
        } while (PageSize < 32);
        PageMask = PageSize - 1;
        Pages = 0;
        Count = 0;
        PageCount = 0;
        Valid = 1;
    }
    ~ContArr() {   // 0x00589950, as 0x00584540 writes it
        int i = 0;
        if (PageCount > 0) do {
            HT_5ab670* p = Pages[i];
            delete[] p;
            i++;
        } while (i < PageCount);
        ::operator delete(Pages); Pages = 0; PageCount = 0; Count = 0;
    }
};
struct STable {   // was struct stub_0x00585bf0: the class whose destructor is 0x00585c30 (??1STable@@QAE@XZ); new STable[] in 0x00584540 pairs this ctor with it
    ContArr cont;          // +0x00
    CXStrF28 e4;           // +0x1c
    CXStrF c8;             // +0x38
    STable();   // 0x00585bf0 (was stub_0x00585bf0())
};
// 0x00585bf0
STable::STable() {   // 0x00585bf0
}
// Link-steering item, NOT recovered source: never called (/OPT:REF
// drops it); at the default inline depth the qualified call stays a call, so VC6 makes the implicit ~STable out of line here,
// right after the ctor, as eqgame has it. With 0x00584540's copy de-defined, this object's copy (and its EH data) is the only one.
void tu_context_00585bf0_2(STable* p) { p->STable::~STable(); }   // Link-steering item, NOT recovered source
#pragma optimize("", on)

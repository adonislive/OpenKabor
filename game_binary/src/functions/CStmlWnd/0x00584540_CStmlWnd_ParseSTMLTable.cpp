#include <stdlib.h>  // atoi (the real C runtime header)
#include <ctype.h>  // iswspace (the real C runtime header)
// On ArrayClass2.h. Its inline Init expands at the per-cell containers' construction unless
// inline-budget weight declines it there; the weights below (in ContB1() / ContB2(), four before the pass-2 cell, and the 20 Burns at
// the top of ParseSTMLTable) give the original's calls of 0x00592840 and the original's 5600 bytes (measured).
#include "CXWnd.h"
#include "CXStr.h"
#include "CTextureFont.h"
// GetWidth 0x005a4870 is called below through a member pointer typed (char) on purpose: the plain call is longer (measured with an int parameter, 16 bytes; again with GetWidth's unsigned short, with ParseSTML 0x005826a0's calls plain too)
struct RetStr;
#include "ArrayContainer.h"
// 0x00584540 CStmlWnd::ParseSTMLTable (Mac ParseSTMLTable(CXStr, int*, CXStr, SParseVariables*)), 5596 bytes
// The callees' calling conventions, as the original's code has them:
//   member functions for: 0x005899c0 0x005896d0 0x005c5de0
//     0x005898b0 0x00591cd0 0x005894a0 0x0058a020 0x0058a9c0 0x0058ad00 0x0058a610
//     0x0058a080 0x00577e80 0x00581250 0x005812d0 0x005811f0 0x00582580
//   initializeArrayElements(0x005c6868) takes FIVE args (arr,size,count,ctor=0x585bf0,dtor=0x585c30)
//   cap = need + need + 8
//   col declared before row, in the original's order

#include "Interlocked.h"



void __stdcall initializeArrayElements_t(char* arr, int elemSize, int count, void* ctor, void* dtor); // stdcall 0x005c6868
struct HT40;   // the 0x28-byte table row: destructor 0x00589ec0 (??1HT40@@QAE@XZ); defined below, after STempTableCell.h
struct HT_5ab670 { char pad[0x1c]; ~HT_5ab670(); };   // the 0x1c-byte element: destructor 0x0058a5a0 (??1HT_5ab670@@QAE@XZ)
struct stub_destroyStyledTextElementsArray { char pad[0x1c]; ~stub_destroyStyledTextElementsArray(); };   // the 0x1c-byte element: destructor 0x00589460

// ---- plain local CXStr: no ctor/dtor, cleanup written as ordinary statements ----
struct CXStrNd {
    int* rep;
};

// ---- block-scoped CXStr WITH a destructor: gets its own EH state, so the
//      original's EH state ladder around the tag dispatch appears ----
struct CXStrO : CXStrNd {
    CXStrO()  { rep = 0; }
    ~CXStrO() { if (rep) ((CXStr*)this)->FreeRep((int)(rep)); rep = 0; } // 0x00575dc0
};

// ---- by-value param type whose copy ctor is OUT OF LINE (CALL 0x0040221d) ----
typedef CXStr CXStr;   // was a look-alike type (CXStr close-out)

// ---- by-value param type whose copy ctor is inline (the reference count increment at the call site) ----
struct CXStrI {
    int* rep;
    CXStrI(const CXStr& o) {
        if (o.rep) { int zero; int* volatile vp = (int*)o.rep; INTERLOCKED_INCREMENT(vp, zero); }
        rep = (int*)o.rep;
    }
    ~CXStrI() { if (rep) ((CXStr*)this)->FreeRep((int)(rep)); } // 0x00575dc0
};

// ---- CSize: 8 bytes, the ParseSTML out-parameter (m[0]=h, m[1]=w) ----
struct CSize { int cx, cy; };

// ---- CRect: 16 bytes, ctor 0x0057a810, passed BY VALUE to ParseSTML ----
struct CRect {
    int l, t, r, b;
    CRect(int a, int bb, int c, int d);   // declared only -> CALL 0x0057a810
};

// ---- SoeUtil paged array (init at 0x00592840) ----
class STempTableCell;   // ArrayClass2<STempTableCell>::Assure 0x005894a0
struct HashTabOfHT40 {   // definer's declaration (0x005896d0_ArrayClass2_STempTableRow_Assure.cpp)
    void resizeHashTableForNewSize(unsigned int newCapacity);   // 0x005896d0
};
// Left on purpose: the definer's declaration -- 0x005898b0 (ArrayClass2/0x005898b0_ArrayClass2_STempTableRow_GetElementRefIdx.cpp) is still defined on HT3 under that link name (name_va.txt), so the call goes through it.
struct HT3 {   // definer's declaration (0x005898b0_ArrayClass2_STempTableRow_GetElementRefIdx.cpp)
    int GetElementRefIdx(int idx);   // 0x005898b0
};
struct HashTabOfHE28 {   // definer's declaration (0x005899c0_ArrayClass2_ArrayClass2_STableCell_Assure.cpp)
    void resizeHashTableForNewIndex(unsigned int newCapacity);   // 0x005899c0
};
// Left on purpose: the definer's declaration -- 0x0058a610 (STable/0x0058a610_STable_operator=.cpp) is still defined on HT_L3 under that link name (name_va.txt), so the call goes through it.
struct HT_L3 {   // definer's declaration (STable/0x0058a610_STable_operator=.cpp)
    void* CopyFrom(void* srcParam);   // 0x0058a610
};
// Left on purpose: the definer's declaration -- 0x0058a9c0 (ArrayClass2/0x0058a9c0_ArrayClass2_STextLine_operator=.cpp) is still defined on StyledTextHashTable under that link name (name_va.txt), so the call goes through it.
struct StyledTextHashTable {   // definer's declaration (0x0058a9c0_ArrayClass2_STextLine_operator=.cpp)
    StyledTextHashTable* CopyFrom(StyledTextHashTable* src);   // 0x0058a9c0
};
struct HashTabOfHT44 {   // definer's declaration (0x0058ad00_ArrayClass2_STableCell_Assure.cpp)
    void resizeHashTableBuckets(int newCapacity);   // 0x0058ad00
};
#include "ArrayClass2.h"   // the page-size init Init is inline there: the weights in ContB1() / ContB2() keep the cells' Init a CALL (see below); this object's out-of-line ArrayClass2<CXStr>::Init is de-defined in dedefine.txt (the keeper is 0x005926a0's copy at 0x00592840), as for the other objects that emit it
#include "CStmlWnd.h"
#include "CXWndDrawTemplate.h"
#include "STempTableCell.h"
// the 0x28-byte table row (STempTableRow) under its dtor's link name ??1HT40 (0x00589ec0): its cells, then the TR tag's colour and the
// row's height
struct HT40 {
    ArrayClass2<STempTableCell> Cells;   // +0x00
    int  Unknown1C;                       // +0x1C (this file does not read it)
    int  BGColor;                         // +0x20 the TR tag's BGCOLOR (ParseTagColor; the window's BGColor by default)
    int  Height;                          // +0x24 pass 1: the tallest cell + 2; pass 2 adds it to the table's height
    ~HT40();
};
// Left on purpose (measured): SoeArr is a local look-alike of ArrayClass2 (ArrayClass2.h's field names) with this function's
// construction and read forms (At / CellCount through this; a row is HT40).
// Its page table is untyped (void**; each use casts to its element: a row HT40, a width int, a table row ArrayClass2<Cont>, a cell's line) because
// RowArr, WidthArr, ContArr and the cells' line arrays share this one base (measured): as a template SoeArr<T>, or as four structs
// each with its own typed Pages, ParseSTMLTable is 5392 bytes instead of 5600 and ~Tables an out-of-line copy (5632 bytes with the uses typed too).
struct SoeArr {
    int  PageSize; unsigned int PageMask; int PageShift; void** Pages; int Count; int PageCount; bool Valid;
    SoeArr() {}
    SoeArr(int pageSize) { ((ArrayClass2<CXStr>*)this)->Init(pageSize); }   // 0x00592840
    void Init(int pageSize) { ((ArrayClass2<CXStr>*)this)->Init(pageSize); }   // 0x00592840
    // reads through `this` -- a distinct symbol from a direct rows.field read,
    // so this load gets its own value number and is recomputed, as the original does
    int  At(int i)
    {
        return (int)&((HT40**)Pages)[i >> PageShift][PageMask & (unsigned)i];
    }
    int  CellCount(int i)
    {
        return ((HT40**)Pages)[i >> PageShift][PageMask & (unsigned)i].Cells.Count;
    }
};
// a page / element addressed by raw pointer

#pragma optimize("t", on)   // this dtor's out-of-line copy (an EH unwind target) is /Ot like the original's 0x00589660 / 0x00589950 / 0x005898e0 -- at the default it would call an out-of-line vector deleting destructor
// rows: 0x28-stride cells, page dtor 0x00589ec0
struct RowArr : SoeArr {
    RowArr(int c) : SoeArr(c) {}
    ~RowArr() {
        int i = 0;
        if (PageCount > 0) do {
            void* p = Pages[i];
            delete[] (HT40*)p;   // ??_M 0x005c64b0 + ~HT40 0x00589ec0 + operator delete 0x005c63b3
            i++;
        } while (i < PageCount);
        ::operator delete(Pages); Pages = 0; PageCount = 0; Count = 0;  // 0x005c63b3
    }
};
#pragma optimize("", on)
// widths: plain int pages, each operator_delete'd
struct WidthArr : SoeArr {
    WidthArr(int c) : SoeArr(c) {}
    ~WidthArr() {
        int i = 0;
        if (PageCount > 0) do { int* e = ((int**)Pages)[i]; ::operator delete(e); i++; } while (i < PageCount);  // 0x005c63b3
        void* se = Pages; ::operator delete(se); Pages = 0; PageCount = 0; Count = 0;  // 0x005c63b3: the definer 0x00585b20's form (the table read into a local): Tables' dtor copy is then the binary's 0x00585b20 (was ::operator delete(pages), three scratch-register picks off)
    }
};
// The original keeps rows and widths next to each other, widths 0x1c above rows, and destroys
// widths before rows: they are two members of one 56-byte object.
struct Tables {
    RowArr   a;
    WidthArr b;
    Tables() : a(0x20), b(0x20) {}
};

#pragma optimize("t", on)   // this dtor's out-of-line copy (an EH unwind target) is /Ot like the original's 0x00589660 / 0x00589950 / 0x005898e0 -- at the default it would call an out-of-line vector deleting destructor
// cont: 0x1c-stride elements, page dtor 0x0058a5a0
struct ContArr : SoeArr {
    ContArr(int c) : SoeArr(c) {}
    ~ContArr() {
        int i = 0;
        if (PageCount > 0) do {
            void* p = Pages[i];
            delete[] (HT_5ab670*)p;   // ??_M 0x005c64b0 + ~HT_5ab670 0x0058a5a0 + operator delete 0x005c63b3
            i++;
        } while (i < PageCount);
        ::operator delete(Pages); Pages = 0; PageCount = 0; Count = 0;  // 0x005c63b3
    }
};
#pragma optimize("", on)
// CXStr field (default-zero, FreeRep on dtor)
struct CXStrF : CXStrNd {
    CXStrF() { rep = 0; }
    ~CXStrF() { if (rep) ((CXStr*)this)->FreeRep((int)(rep)); rep = 0; } // 0x00575dc0
};
// a CXStr at offset 0 inside a 28-byte aggregate, as the original's object is
struct CXStrF28 : CXStrNd {
    int pad[6];
    CXStrF28() { rep = 0; }
    ~CXStrF28() { if (rep) ((CXStr*)this)->FreeRep((int)(rep)); rep = 0; } // 0x00575dc0
};

// The original keeps cont, e4 (cont + 0x1c) and c8 (e4 + 0x1c) next to each other and
// tears them down c8 -> e4 -> cont (EH states 0xf, 0xe, 3): one 60-byte object whose
// members are constructed cont, e4, c8.
// (the aggregate is now the element class STable below -- was struct Deep here)

// styled-text container built per cell: 0x2c bytes
// cbuild +0x1c..+0x28 written as one by-value 4-int temp (args evaluated right-to-left: height, width, 0, 0)
struct Rect4 { int l, t, r, b; Rect4(int a, int b2, int c, int d) { l = a; t = b2; r = c; b = d; } };
struct Cont {
    SoeArr arr;        // 0x00 .. 0x1b
    int    rectLeft;         // 0x1c
    int    rectTop;         // 0x20
    int    rectRight;         // 0x24
    int*   nine_c;     // 0x28
};

// pass-1 per-cell container: ctor = Init + zero the four scalars, dtor = the
// destroyStyledTextElements(3) page loop.  Block-scoped inside the pass-1 inner
// loop, which is what produces the original's EH state 0xb / back-to-4 pair.
#pragma optimize("t", on)   // the TU's first delete[] of the 0x1c element is here, so its compiler-generated ??_E (0x0058a020) takes the /Ot form
struct ArrB1 : SoeArr {   // the cell's ArrayClass2<STextLine> -- its dtor / Reset shape (ArrayClass2.h: ~ArrayClass2() { Reset(); }); the extra levels put the page delete[]'s ??_E below everything else, as the original's decline order needs
    void Reset() {
        int i = 0;
        if (PageCount > 0) {
            do {
                void* p = Pages[i];
                delete[] (stub_destroyStyledTextElementsArray*)p;
                i++;
            } while (i < PageCount);
        }
        ::operator delete(Pages);  // 0x005c63b3
        Pages = 0; PageCount = 0; Count = 0;
    }
    ~ArrB1() { Reset(); }
};
// inline-budget weight (dead self-stores, no code) spent inside the cell containers' constructors (measured): on
// ArrayClass2.h the page-size init Init is inline, and without these the two cells' Init calls expand in place (the function 5776 bytes).
inline void BurnCellRect5(Cont* c) { c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; }
inline void BurnCellRect20(Cont* c) { c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; c->rectLeft = c->rectLeft; }
struct ContB1 : Cont {
    ContB1() { BurnCellRect5(this); arr.Init(0x20); nine_c = 0; rectRight = 0; rectTop = 0; rectLeft = 0; }   // the weight keeps ArrayClass2.h's inline Init a CALL here (0x00592840), as the original
    ~ContB1() { ((ArrB1*)&arr)->~ArrB1(); }   // was the page loop written out here with ((ArrayContainer*)(Elem*)p)->destroyStyledTextElements(3) -- the hand-written ??_E 0x0058a020; now a CALL of the compiler-generated ??_Estub_destroyStyledTextElementsArray
};
#pragma optimize("", on)
#pragma optimize("t", on)   // this dtor's out-of-line copy (an EH unwind target) is /Ot like the original's 0x00589660 / 0x00589950 / 0x005898e0 -- at the default it would call an out-of-line vector deleting destructor
// pass-2 per-cell container: same ctor, dtor frees each page's element array.
struct ContB2 : Cont {
    ContB2() { BurnCellRect20(this); arr.Init(0x20); nine_c = 0; rectRight = 0; rectTop = 0; rectLeft = 0; }   // the same, a larger weight (5 stores leave the Init inline here)
    ~ContB2() {
        int i = 0;
        if (arr.PageCount > 0) {
            do {
                void* p = arr.Pages[i];
                delete[] (stub_destroyStyledTextElementsArray*)p;   // ??_M 0x005c64b0 + ~stub_destroyStyledTextElementsArray 0x00589460 + operator delete 0x005c63b3
                i++;
            } while (i < arr.PageCount);
        }
        ::operator delete(arr.Pages);  // 0x005c63b3
        arr.Pages = 0; arr.PageCount = 0; arr.Count = 0;
    }
};
#pragma optimize("", on)

// 0x3c-stride styled-text element: ctor 0x00585bf0, dtor 0x00585c30.
// Declared-only so `new STable[n]` lowers to operator new + the vector-ctor
// iterator under an EH state, exactly as the original does.
// Left on purpose: STable is the 0x3c-byte table element, an STML class with no definition in include/ (CStmlWnd.h only forward-declares it); its copy 0x0058a610 is still on the stand-in HT_L3 (see that file's note).
struct STable {   // was the local name STable -- the 0x3c-byte element (ctor 0x00585bf0, dtor 0x00585c30 ??1STable@@QAE@XZ)
                  // also ParseSTMLTable's local aggregate dp (was struct Deep, whose own dtor copy ??1Deep never
                  // folded with ~STable's: EH copies fold only under one name); its implicit dtor is 0x00585c30 (the definer STextLine retired)
    ContArr  cont;      // 0x00 .. 0x1b
    CXStrF28 e4;        // 0x1c .. 0x37
    CXStrF   c8;        // 0x38 .. 0x3b
    STable();
    STable(int) : cont(0x20) {}   // the local's inline form (was Deep())
    void CopyFrom(STable* src);           // 0x0058a610 (STable::operator=, the element copy; on the stand-in HT_L3::CopyFrom)
};

typedef int (__cdecl *CheckFunc)(int);

#pragma optimize("t", on)   // the TU's first delete[] of the 0x3c element is here, so its compiler-generated ??_E (0x0058a080) takes the /Ot form
inline void SmallList_st::Assure(int need)   // CStmlWnd's tables, ArrayClass<STable>'s grow; Add / SetElementIdx / Assure inline as in the original
{
    if (need != 0 && (need > alloc || data == 0)) {
        STable* arr = new STable[need + need + 8];
        if (arr) {
            if (data) {
                // Left on purpose (measured): the copy loop walks both tables by a byte offset stepped by 0x3c (one STable).
                // Indexed (&arr[i] / &data[i], arr + i or i + arr) the copy target's address add takes its operands in the other order
                // (lea ecx, [eax + esi] for [esi + eax]); with off counting elements the function is 5632 bytes, and with two STable*
                // cursors 193 lines differ.
                int i = 0; if (i < count) { int off = 0; do
                {
                    ((HT_L3*)((char*)arr + off))->CopyFrom((void*)((int)data + off)); i++; off += 0x3c;   // 0x0058a610
                } while (i < count); }
            }
            delete[] data;
            alloc = need + need + 8; data = arr;
        } else {
            delete[] data;
            data = 0; alloc = 0; flag = 0;
        }
    }
}
inline void SmallList_st::SetElementIdx(int index, void* value)
{
    if (index >= 0) {
        Assure(index + 1);
        if (data != 0) count = index + 1;
        if (data != 0) ((HT_L3*)&data[index])->CopyFrom(value);   // 0x0058a610
    }
}
inline void SmallList_st::Add(void* value) { SetElementIdx(count, value); }
#pragma optimize("", on)
struct RetStr; struct CXRect;   // the definer 0x005826a0's return / parameter types
// inline-budget weight (dead self-stores, no code) -- see the calls at the top of ParseSTMLTable 0x00584540 (was the view CStmlWnd_l's
// Burn on its table array's allocated count = Tables.alloc)
inline void BurnTablesAlloc(CStmlWnd* w) { w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; w->Tables.alloc = w->Tables.alloc; }   // 0x00584540
inline void BurnContCount(SoeArr* p) { p->Count = p->Count; }   // the same kind of weight on a stack array (no this): see the pass-2 cell


// The original keeps `this` in its frame and reloads it per region, leaving the saved
// registers to hot values (rowspan in the COLSPAN arm). An aggregate member is
// memory-resident by construction, so `this` never competes for a saved register.

// ---- a copy of ParseSTML 0x005826a0 (it comes before 0x00584540 in the binary), in its own namespace ----
// Left on purpose (measured): without this copy ParseSTMLTable is still byte-identical (its block
// order needs only the pad below, a function compiled /Oy- before it), but the build is 0 of 4 (twice): with this object's seven code
// COMDATs gone, link 8447's fold keeps another copy of the CXStr::Empty group (0x00570af0 -> 0x0057f550), as for any code COMDAT
// added to or removed from an object (link lesson).
struct StyledTextElement_2d0 { char pad[0x28]; ~StyledTextElement_2d0(); };   // the 0x28-byte element: destructor 0x00584200 (??1StyledTextElement_2d0@@QAE@XZ) -- for the ParseSTML copy's ~ArrElem
// --: the predecessor's data and C-library names, spelled as their definers define them (as 0x005826a0 declares them) --
#include <string.h>  // _strnicmp
extern "C" int __cdecl iswspace(unsigned short);   // 0x005ca2d1
typedef int (__cdecl* iswspace_char_t)(char);
int __cdecl GetLocaleIndex(void);   // 0x00435f22
struct StmlEl_v1 { void* CopyStyledTextElement(StmlEl_v1* s); };   // 0x00588ce0
struct AE1_t { AE1_t* InitTextLine(); };   // 0x00589440
#include "CSidlManager.h"   // CSidlManager::FindTexture 0x0059b8e0 (the ParseSTML copy below calls it)
namespace pstml {
#pragma optimize("t", on)
#pragma optimize("y", off)



struct CXStrM {                        // CXStr living as a member (dtor zeroes rep)
    int* rep;
    CXStrM() : rep(0) {}
    explicit CXStrM(int) {}            // member built without a store: the owner's ctor body sets rep
    CXStrM(const CXStrM& o) {
        int* volatile vp;
        int zero;
        int* p = o.rep;
        if (p) { vp = p; INTERLOCKED_INCREMENT(vp, zero); }
        rep = o.rep;
    }
    ~CXStrM() { if (rep) ((CXStr*)this)->FreeRep((int)rep); rep = 0; }   // 0x00575dc0 FreeRep
};

// (local struct CXRect: now CXRect.h)
struct RetStr {
    int field0; int field4;
    RetStr() {}
    RetStr(int a, int b) : field0(a), field4(b) {}   // the two members set in one initializer list
};

struct StyledElem {                    // 16 bytes: a local here, and the element of the this+0x124 array
    int    type;                       // 0x00
    int    val;                        // 0x04
    CXStrM str;                        // 0x08
    int    targ;                       // 0x0c
    static void zeroThrow();           // C++ linkage: /EHsc assumes it MAY throw (extern "C" is nothrow)
    static void zeroCheck(int z) { if (z) zeroThrow(); }   // c1xx: may throw -> str member state 0xb; c2 folds it
    StyledElem() : str(0) { zeroCheck(0); type = 7; val = -1; str.rep = 0; targ = 0; }
};

extern "C" CSidlManager* g_0x00809dbc;      // g_pSidlManager (CSidlManager.h), kept by address on purpose: this file cannot include CSidlManager.h (see the stand-in CSidlManager above)

using ::CTextureFont;   // the real class (CTextureFont.h): this namespace holds the predecessor ParseSTML copy

struct ArrElem {                       // the text line's elements, ArrayClass<StyledTextElement_2d0> (ArrayClass.h's fields), at Layout+0x3c
    ::StyledTextElement_2d0* data;     // +0x00
    int  count;                        // +0x04
    int  alloc;                        // +0x08
    char flag;                         // +0x0c
    ArrElem() { ((AE1_t*)this)->InitTextLine(); }   // 0x00589440
    ~ArrElem() {
        delete[] data;   // ??_M 0x005c64b0 + ~StyledTextElement_2d0 0x00584200 + operator delete 0x005c63b3 -- as the real ParseSTML 0x005826a0
        data = 0; alloc = 0; count = 0;
    }
};

struct Layout {
    int          lineHeight;           // 0x00
    unsigned int curWidth;             // 0x04
    int          f08;                  // 0x08
    int          f0c;                  // 0x0c
    unsigned int maxWidth;             // 0x10
    CTextureFont* font;                // 0x14
    int          pad18[4];             // 0x18..0x24
    CXStrM       line;                 // 0x28
    int          pad2c[4];             // 0x2c..0x38
    ArrElem      arr;                  // 0x3c
    int          f4c;                  // 0x4c -> RetStr.field4
    int          f50;                  // 0x50
    int          f54;                  // 0x54
    int          f58;                  // 0x58 -> RetStr.field0
};

struct Deep {                          // ONE aggregate, member 0 = deepest slot
    int  textLen;                      // +0x00
    int  underlineDepth;                     // +0x04
    char cc;                           // +0x08 (byte)
    int  boldDepth;                     // +0x0c
};


struct Node { Node* next; int fontValue; int colorValue; };

struct NodeList {                      // RAII: dtor IS the free loop (EH states 3 and 2)
    Node* head;
    NodeList() : head(0) {}
    ~NodeList() { while (head) { Node* p = head; head = p->next; ::operator delete(p); } }   // 0x005c63b3; tests head, no carried local
};

struct BlkF { NodeList fontList; };    // aggregate -> escapes the scalar/temp ranking

struct Blk2 {                          // lastBreak is a standalone scalar local (below)
                                       // (member removed; line kept so labels hold)
    NodeList colorList;
};

#include "CXWndManager.h"

struct CStmlWnd_l {
    char pad[0x400];
    RetStr ParseSTMLCopy(CXStr text, ArrayClass2<STextLine>* lines, CXRect rect, unsigned int flags);   // 0x005826a0 (a local copy of CStmlWnd::ParseSTML)
};

// the pad's counter: a COMDAT (selectany) so /OPT:REF drops it with the pad (eqgame has neither)
__declspec(selectany) int g_ctx_pad_v_00584540 = 0;
extern "C" void g_ctx_pad_CStmlWnd_ParseSTMLTable(void) { g_ctx_pad_v_00584540++; }   // 0x00584540; a non-empty pad (an empty one is dropped under /Gy)

struct CXStrM;  

RetStr CStmlWnd_l::ParseSTMLCopy(CXStr text, ArrayClass2<STextLine>* lines, CXRect rect, unsigned int flags)   // 0x005826a0
{

    if (rect.right - rect.left < 4 && !(flags & 0x10000)) {
        return RetStr(0, 0);
    }

    Layout layout;                                   // EH state 1
    ((::CStmlWnd*)this)->InitializeTempVariables((SParseVariables*)(&layout), rect.left, rect.top, rect.right, rect.bottom);   // 0x00582420

    Deep dv;
    if (text.rep) { dv.textLen = ((int*)text.rep)[2]; dv.boldDepth = 0; dv.underlineDepth = 0; }
    else          { dv.textLen = 0;           dv.boldDepth = 0; dv.underlineDepth = 0; }

    BlkF bf;
    Blk2 b2;  int lastBreak;                     // lastBreak as a standalone scalar (Blk2 kept)
    Node*& fontStack = bf.fontList.head;
    Node*& colorStack = b2.colorList.head;
    ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
    (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, 0);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

    lastBreak = -1;
    char pendingBreak = 0;
    char noWrap = (char)((flags >> 16) & 1);
    ((::CStmlWnd*)this)->ResetLinesStructure((void*)(lines));

    int curPos = 0;
    int curChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int, CXStr))&::CStmlWnd::GetThisChar)(curPos, text);   // cast kept on purpose (measured): without it the code differs
    int startPos;                                    // function scope

    if (curPos < dv.textLen) {
        do {
            startPos = curPos;
            if (((iswspace_char_t)iswspace)((char)curChar) != 0) {   // cast kept on purpose (measured): without it the code differs
                if ((lastBreak != curPos - 1 || pendingBreak == 0) &&
                    (layout.arr.count != 0 || (layout.line.rep != 0 && ((int*)layout.line.rep)[2] != 0))) {
                    CTextureFont* pf = layout.font;
                    layout.curWidth += pf->GetWidth(' ');   // 0x005a4870
                    if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                        int h = pf->GetHeight();
                        if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();
                        ((CXStr*)(&layout.line))->operator+=(" ");   // 0x005fbefc
                    } else {
                        layout.curWidth -= pf->GetWidth(' ');   // 0x005a4870
                        ((::CStmlWnd*)this)->AddTextPieceToLine((SParseVariables*)(&layout));   // 0x00581250
                        ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                        ((::CStmlWnd*)this)->ResetTempVariablesForNewLine((SParseVariables*)(&layout));   // 0x00582580
                        ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    }
                }
                lastBreak = curPos;                      // the guard-false fall-through
LAB_00583fd4:
                pendingBreak = 1;
            } else {
                short sc = (short)curChar;
                if (sc == 0x3c) {
                    if (layout.line.rep != 0 && ((int*)layout.line.rep)[2] != 0) ((::CStmlWnd*)this)->AddTextPieceToLine((SParseVariables*)(&layout));   // 0x00581250
                    CXStrM tagBody;                          // EH state 5
                    ((::CStmlWnd*)this)->GetNextChar(&curPos, text);
                    (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStr, CXStrM*, int*, char))&::CStmlWnd::FastForwardToEndOfTag)(text, &tagBody, &curPos, '>');   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    CXStrM token;                            // EH state 6
                    int tagPos = 0;
                    (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, void*, int))&::CStmlWnd::GetNextTagPiece)(tagBody, &token, &tagPos, (void*)::CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584130
                    char c0 = (char)curChar;
                    if (token.rep != 0 && 0 < ((int*)token.rep)[2]) {
                        if (((int*)token.rep)[3] == 0) c0 = *(char*)(token.rep + 5);
                        else c0 = (char)((CXStr*)&token)->GetChar(0);
                    }
                    if (c0 == '/') {
                        Node* p;
                        if (((CXStr*)(&token))->operator==((unsigned char*)"/C") != 0) {   // 0x0062abc8
                            if (fontStack != 0) {
                                p = fontStack; fontStack = p->next;
                                ::operator delete(p);
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"/FONT") != 0 && fontStack != 0) {   // 0x0062abc0
                            p = fontStack; fontStack = p->next;
                            ::operator delete(p);
                        }
                        if (((CXStr*)(&token))->operator==((unsigned char*)"/F") != 0) {   // 0x0062abbc
                            if (fontStack != 0) {
                                p = fontStack; fontStack = p->next;
                                ::operator delete(p);
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"/B") != 0) {   // 0x0062abb8
                            dv.boldDepth = dv.boldDepth - 1;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"/U") != 0) {   // 0x0062abb4
                            dv.underlineDepth = dv.underlineDepth - 1;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"/A") != 0) {   // 0x0062abb0
                            if (colorStack != 0) {
                                p = colorStack; colorStack = p->next;
                                ::operator delete(p);
                            }
                        } else {
                            ((CXStr*)(&token))->operator==((unsigned char*)"/BODY");   // 0x0062aba8
                        }
                        if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                        else pendingBreak = 0;
                        lastBreak = curPos;
                    } else if (((CXStr*)(&token))->operator==((unsigned char*)"C") != 0) {   // 0x005fe834
                        unsigned int cCol = 0xff000000;
                        int cFont = (int)((::CStmlWnd*)this)->FontPointer;
                        if (fontStack != 0) { cCol = (unsigned int)fontStack->colorValue; cFont = fontStack->fontValue; }
                        CXStrM cArg;                             // EH state 7
                        (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &cArg, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(cArg, &cCol);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        int cVal = (int)cCol;                    // the colour, live across the new
                        int cF   = cFont;                        // the font, live across the new
                        Node* n = (Node*)::operator new(0xc);
                        if (n != 0) { n->next = fontStack; n->fontValue = cF; n->colorValue = cVal; }
                        else n = 0;
                        fontStack = n;
                        if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                        else pendingBreak = 0;
                        lastBreak = curPos;
                    } else {
                        if (((CXStr*)(&token))->operator==((unsigned char*)"F") != 0) {   // 0x0060cc20
                            int fColor2 = (int)((::CStmlWnd*)this)->TextColor;
                            int fFont2 = (int)((::CStmlWnd*)this)->FontPointer;
                            if (fontStack != 0) { fColor2 = fontStack->colorValue; fFont2 = fontStack->fontValue; }
                            CXStrM sizeArg;                             // EH state 8
                            (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &sizeArg, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            char cv;
                            if (sizeArg.rep == 0) cv = 0;
                            else if (0 >= ((int*)sizeArg.rep)[2]) cv = 0;
                            else if (((int*)sizeArg.rep)[3] == 0) cv = *(char*)(sizeArg.rep + 5);
                            else cv = (char)((CXStr*)&sizeArg)->GetChar(0);
                            int idx = (int)cv - 0x31;
                            if (idx >= 0 && idx <= 6) {
                                CTextureFont** p;   // the manager's font idx (Fonts[idx], inlined: past the ends, the first)
                                if (idx >= g_pCXWndManager->Fonts.count || (p = &g_pCXWndManager->Fonts.data[idx],   // 0x00809db4
                                                                  g_pCXWndManager->Fonts.data == 0))   // 0x00809db4
                                    p = g_pCXWndManager->Fonts.data;   // 0x00809db4
                                if (*p != 0) fFont2 = (int)*p;
                                int f2c = fColor2;               // the colour, live across the new
                                int f2f = fFont2;                // the font, live across the new
                                Node* n = (Node*)::operator new(0xc);
                                if (n != 0) { n->next = fontStack; n->fontValue = f2f; n->colorValue = f2c; }
                                else n = 0;
                                fontStack = n;
                            }
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"BR") != 0 ||   // 0x00609198
                                   ((CXStr*)(&token))->operator==((unsigned char*)"P") != 0) {   // 0x0060f998
                            pendingBreak = 1;
                            lastBreak = curPos;
                            ::CTextureFont* pf = ((::CStmlWnd*)this)->FontPointer;
                            int h = pf->GetHeight();
                            if (layout.lineHeight <= h) {
                                ::CTextureFont* pf2 = ((::CStmlWnd*)this)->FontPointer;
                                layout.lineHeight = pf2->GetHeight();
                            }
                            ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                            ((::CStmlWnd*)this)->ResetTempVariablesForNewLine((SParseVariables*)(&layout));   // 0x00582580
                            (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"FONT") != 0) {   // 0x0062aba0
                            int fd = (int)((::CStmlWnd*)this)->FontPointer;         // LOAD as its own named local, FIRST
                            unsigned int fColor = 0xff000000;
                            int fFont = fd;
                            char fSet = 0;
                            if (fontStack != 0) {
                                fColor = (unsigned int)fontStack->colorValue;
                                fFont = fontStack->fontValue;
                            }
                            int attrChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, int*))&::CStmlWnd::FastForwardPastSpaces)(tagBody, &tagPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            for (;;) {
                                int tlen;
                                if (tagBody.rep) tlen = ((int*)tagBody.rep)[2]; else tlen = 0;
                                if (tagPos >= tlen) break;
                                while (((iswspace_char_t)iswspace)((char)attrChar) == 0 && (short)attrChar != 0) {   // cast kept on purpose (measured): without it the code differs
                                    CXStrM attrVal;                       // GetNextTagPiece 0x00582090's out parameter
                                    CXStrM attrArg;                       // FastForwardPastQuotesAndGetNextTagPiece 0x005821b0's out parameter
                                    attrChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, void*, int))&::CStmlWnd::GetNextTagPiece)(tagBody, &attrVal, &tagPos, (void*)::CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584120
                                    if (((CXStr*)(&attrVal))->operator==((unsigned char*)"COLOR") != 0) {   // 0x0062ab98
                                        fSet = 1;
                                        attrChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &attrArg, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(attrArg, &fColor);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    } else if (((CXStr*)(&attrVal))->operator==((unsigned char*)"FACE") != 0) {   // 0x00600c9c
                                        fSet = 1;
                                        attrChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &attrArg, &tagPos, 1);   // 0x005821b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, int*))&::CStmlWnd::ParseTagFace)(attrArg, &fFont);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    }
                                }
                                attrChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int*, CXStrM))&::CStmlWnd::GetNextChar)(&tagPos, tagBody);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            }
                            if (fSet != 0) {
                                int nv2 = (int)fColor;                  // live across the new
                                int nv1 = fFont;                        // live across the new
                                Node* n = (Node*)::operator new(0xc);
                                if (n != 0) { n->next = fontStack; n->fontValue = nv1; n->colorValue = nv2; }
                                else n = 0;
                                fontStack = n;
                            }
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"B") != 0) {   // 0x005fe848
                            dv.boldDepth = dv.boldDepth + 1;
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"U") != 0) {   // 0x0060fa58
                            dv.underlineDepth = dv.underlineDepth + 1;
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"A") != 0) {   // 0x00600cb0
                            int savedIdx = ((::CStmlWnd*)this)->LinkElements.Count;
                            StyledElem elem;                               // EH state 0xb
                            int aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, int*))&::CStmlWnd::FastForwardPastSpaces)(tagBody, &tagPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            for (;;) {
                                int tlen;
                                if (tagBody.rep) tlen = ((int*)tagBody.rep)[2]; else tlen = 0;
                                if (tagPos >= tlen) break;
                                while (((iswspace_char_t)iswspace)((char)aNameChar) == 0 && (short)aNameChar != 0) {   // cast kept on purpose (measured): without it the code differs
                                    CXStrM aName;
                                    CXStrM aVal;
                                    aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, void*, int))&::CStmlWnd::GetNextTagPiece)(tagBody, &aName, &tagPos, (void*)::CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584120
                                    if (((CXStr*)(&aName))->operator==((unsigned char*)"HREF") != 0) {   // 0x0062ab90
                                        aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        if (_strnicmp(((CXStr*)(&aVal))->operator char*(), "FILE:///", 8) == 0) {   // 0x0062ab84
                                            elem.type = 0;
                                            int j = 8;
                                            for (;;) {
                                                int vlen;
                                                if (aVal.rep) vlen = ((int*)aVal.rep)[2]; else vlen = 0;
                                                int j8 = j - 8;
                                                if (j8 >= vlen - 8) break;
                                                if (aVal.rep == 0) dv.cc = 0;
                                                else if (j >= ((int*)aVal.rep)[2]) dv.cc = 0;
                                                else if (((int*)aVal.rep)[3] == 0) dv.cc = *((char*)aVal.rep + j + 0x14);
                                                else dv.cc = (char)(((CXStr*)&aVal)->*(int (__fastcall CXStr::*)(int, int))&CXStr::GetChar)(j8, j);   // cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                                                ((CXStr*)(&elem.str))->operator+=(dv.cc);
                                                j = j + 1;
                                            }
                                        }
                                    } else if (((CXStr*)(&aName))->operator==((unsigned char*)"SOVREPORT") != 0) {   // 0x0062ab78
                                        aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        elem.type = 5;
                                        (((CXStr*)&elem.str)->*(void (CXStr::*)(int*))(CXStr& (CXStr::*)(const CXStr&))&CXStr::operator=)((int*)&aVal);   // casts kept on purpose (measured): without them the code differs; the value does not convert to this type (C2440)
                                    } else if (((CXStr*)(&aName))->operator==((unsigned char*)"WNDNOTIFY") != 0) {   // 0x0062ab6c
                                        aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 0);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        elem.type = 6;
                                        (((CXStr*)&elem.str)->*(void (CXStr::*)(int*))(CXStr& (CXStr::*)(const CXStr&))&CXStr::operator=)((int*)&aVal);   // casts kept on purpose (measured): without them the code differs; the value does not convert to this type (C2440)
                                    } else if (((CXStr*)(&aName))->operator==((unsigned char*)"TARGET") != 0) {   // 0x00600cb4
                                        aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &aVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, int*))&::CStmlWnd::ParseLinkTarget)(aVal, &elem.targ);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    }
                                }
                                aNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int*, CXStrM))&::CStmlWnd::GetNextChar)(&tagPos, tagBody);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            }
                            int n = ((::CStmlWnd*)this)->LinkElements.Count;
                            ::ArrayClass2<SLinkInfo>* ea = &((::CStmlWnd*)this)->LinkElements;
                            if (n >= 0) {
                                ea->Assure(n + 1);   // 0x0058aee0
                                if (ea->Valid != 0) ea->Count = n + 1;
                                {
                                    if (ea->Valid != 0) {
                                        ((StmlEl_v1*)((StyledElem*)ea->Pages[n >> ea->PageShift]
                                            + (ea->PageMask & n)))->CopyStyledTextElement((StmlEl_v1*)(&elem));   // 0x00588ce0
                                    }
                                }
                            }
                            Node* cn = (Node*)::operator new(8);
                            if (cn != 0) { cn->next = colorStack; cn->fontValue = savedIdx; }
                            else cn = 0;
                            colorStack = cn;
                            if (pendingBreak != 0 && lastBreak == startPos - 1) pendingBreak = 1;
                            else pendingBreak = 0;
                            lastBreak = curPos;
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"HEAD") != 0) {   // 0x00600be4
                            CXStrM headText;                     // constructed first
                            CXStrM tagBody2;                     // constructed second
                            {                                    // depth+1 -> group B one slot deeper
                            int p2 = curPos;
                            curChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int*, CXStr))&::CStmlWnd::GetNextChar)(&curPos, text);       // 0x005825b0; the loop's peel: ends in a jump; cast kept on purpose (measured): without it the code differs
                            goto HEAD_ENTER;
HEAD_TITLE:                                                              // interposed: makes the peel end in a jump
                            curPos = p2;
                            (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM))&::CStmlWnd::ParseSTMLHead)(headText);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            goto HEAD_DONE;
HEAD_ENTER:
                            while (1) {                                  // L6c: while(1)+break is NOT rotated
                                if (curPos >= dv.textLen) break;
                                if ((short)curChar == 0x3c) {
                                    p2 = curPos;
                                    ((::CStmlWnd*)this)->GetNextChar(&p2, text);
                                    (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStr, CXStrM*, int*, char))&::CStmlWnd::FastForwardToEndOfTag)(text, &tagBody2, &p2, '>');   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    int tp2 = 0;
                                    (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int, CXStrM))&::CStmlWnd::GetThisChar)(tp2, tagBody2);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, void*, int))&::CStmlWnd::GetNextTagPiece)(tagBody2, &token, &tp2, (void*)::CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584130
                                    if (((CXStr*)(&token))->operator==((unsigned char*)"/HEAD") != 0) {   // 0x0062ab64
                                        goto HEAD_TITLE;             // the title block hoisted
                                    }
                                    if (tagBody2.rep) ((CXStr*)(&tagBody2))->FreeRep((int)tagBody2.rep);
                                    tagBody2.rep = 0;
                                    if (token.rep) ((CXStr*)(&token))->FreeRep((int)token.rep);
                                    token.rep = 0;
                                    curChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int, CXStr))&::CStmlWnd::GetThisChar)(curPos, text);   // cast kept on purpose (measured): without it the code differs
                                }
                                (((CXStr*)&headText)->*(void (CXStr::*)(unsigned short))&CXStr::operator+=)((short)curChar);   // cast kept on purpose (measured): it picks the unsigned short overload; without it the overloaded CXStr::operator+= cannot be picked (C2568)
                                curChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int*, CXStr))&::CStmlWnd::GetNextChar)(&curPos, text);   // 0x005825b0; the loop's latch: ends in a jump; cast kept on purpose (measured): without it the code differs
                            }
HEAD_DONE: ;
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"BODY") != 0) {   // 0x0062ab5c
                            ((::CStmlWnd*)this)->ResetLinesStructure((void*)(lines));
                            ((::CStmlWnd*)this)->InitializeTempVariables((SParseVariables*)(&layout), rect.left, rect.top, rect.right, rect.bottom);   // 0x00582420
                            ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
                            (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            int bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, int*))&::CStmlWnd::FastForwardPastSpaces)(tagBody, &tagPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            for (;;) {
                                int tlen;
                                if (tagBody.rep) tlen = ((int*)tagBody.rep)[2]; else tlen = 0;
                                if (tagPos >= tlen) break;
                                while (((iswspace_char_t)iswspace)((char)bNameChar) == 0 && (short)bNameChar != 0) {   // cast kept on purpose (measured): without it the code differs
                                    CXStrM bName;
                                    CXStrM bVal;
                                    bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, void*, int))&::CStmlWnd::GetNextTagPiece)(tagBody, &bName, &tagPos, (void*)::CStmlWnd::IsCharacterNotEquals, 1);   // 0x00582090; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00584120
                                    if (((CXStr*)(&bName))->operator==((unsigned char*)"TEXT") != 0) {   // 0x0062ab54
                                        unsigned int col = ((::CStmlWnd*)this)->TextColor;
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(bVal, &col);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        ((::CStmlWnd*)this)->TextColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)"LINK") != 0) {   // 0x0062ab4c
                                        unsigned int col = ((::CStmlWnd*)this)->LinkColor;
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(bVal, &col);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        ((::CStmlWnd*)this)->LinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)"VLINK") != 0) {   // 0x0062ab44
                                        unsigned int col = ((::CStmlWnd*)this)->VLinkColor;
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(bVal, &col);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        ((::CStmlWnd*)this)->VLinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)"ALINK") != 0) {   // 0x0062ab3c
                                        unsigned int col = ((::CStmlWnd*)this)->ALinkColor;
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(bVal, &col);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        ((::CStmlWnd*)this)->ALinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)"MLINK") != 0) {   // 0x0062ab34
                                        unsigned int col = ((::CStmlWnd*)this)->MLinkColor;
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(bVal, &col);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        ((::CStmlWnd*)this)->MLinkColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)("BGCOLOR")) != 0) {   // BGCOLOR; 0x0062ab2c (a literal, as this file's own ParseSTMLTable spells it -- no source object defines g_0x0062ab2c)
                                        unsigned int col = ((::CStmlWnd*)this)->BGColor;
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStrM, unsigned int*))&::CStmlWnd::ParseTagColor)(bVal, &col);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        ((::CStmlWnd*)this)->BGColor = col;
                                    } else if (((CXStr*)(&bName))->operator==((unsigned char*)"BACKGROUND") != 0) {   // 0x0062ab20
                                        bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStrM, CXStrM*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(tagBody, &bVal, &tagPos, 1);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        CUITextureInfo* res = (g_0x00809dbc->*(CUITextureInfo* (CSidlManager::*)(CXStrM) const)(CUITextureInfo* (CSidlManager::*)(CXStr) const)&CSidlManager::FindTexture)(bVal);   // 0x0059b8e0 (bVal: this file's CXStr stand-in, by value); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); the inner cast picks CSidlManager.h's FindTexture(CXStr) (the header also declares FindTexture(unsigned int); without it C2440, measured)
                                        if (res != 0) {
                                            ((::CStmlWnd*)this)->DrawTemplate->Background = *res;   // the name's copy: CXStr::operator= 0x00576140
                                        }
                                    }
                                }
                                bNameChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int*, CXStrM))&::CStmlWnd::GetNextChar)(&tagPos, tagBody);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            }
                        } else if (((CXStr*)(&token))->operator==((unsigned char*)"TABLE") != 0) {   // 0x0062ab18
                            ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                            ((::CStmlWnd*)this)->ResetTempVariablesForNewLine((SParseVariables*)(&layout));   // 0x00582580
                            (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
                            ((::CStmlWnd*)this)->ParseSTMLTable(*(const CXStr*)&text, &curPos, *(const CXStr*)&tagBody, (SParseVariables*)(&layout));   // 0x00584540
                        } else {
                            curPos = startPos;
                            CTextureFont* pf = layout.font;
                            layout.curWidth += pf->GetWidth('<');   // 0x005a4870
                            if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                                int h = pf->GetHeight();
                                if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();
                                (((CXStr*)&layout.line)->*(void (CXStr::*)(unsigned short))&CXStr::operator+=)(0x3c);   // cast kept on purpose (measured): it picks the unsigned short overload; without it the overloaded CXStr::operator+= cannot be picked (C2568)
                            } else {
                                int w = pf->GetWidth('<');   // 0x005a4870
                                int* plb = &lastBreak;
                                int prev = *plb;
                                layout.curWidth -= w;
                                if (layout.f54 < prev) {
                                    int t2 = curPos - prev;           // t2 before n2
                                    int n2;
                                    if (layout.line.rep) n2 = ((int*)layout.line.rep)[2]; else n2 = 0;
                                    (((CXStr*)&layout.line)->*(void (CXStr::*)(const CXStrM&))(CXStr& (CXStr::*)(const CXStr&))&CXStr::operator=)((((CXStr*)&layout.line)->*(CXStrM (CXStr::*)(int))&CXStr::Left)(n2 - t2));   // casts kept on purpose (measured): without them the argument types do not match the declaration (C2664); the value does not convert to this type (C2440)
                                    curPos = prev;
                                } else {
                                    curPos = startPos - 1;
                                }
                                ((::CStmlWnd*)this)->AddTextPieceToLine((SParseVariables*)(&layout));   // 0x00581250
                                ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                                ((::CStmlWnd*)this)->ResetTempVariablesForNewLine((SParseVariables*)(&layout));   // 0x00582580
                                ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
                                (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                            }
                            goto LAB_skip1160;
                        }
                    }
                    ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
LAB_skip1160:
                    ;
                } else if (sc == 0x26) {
                    CXStrM ent;                              // EH state 0x14
                    int entPos = curPos;                     // kept apart from curPos, which is restored from it
                    int entChar = 0x20;
                    ((::CStmlWnd*)this)->GetNextChar(&curPos, text);
                    (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(CXStr, CXStrM*, int*, char))&::CStmlWnd::FastForwardToEndOfTag)(text, &ent, &curPos, ';');   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    if ((((::CStmlWnd*)this)->*(char (::CStmlWnd::*)(CXStrM, int*))&::CStmlWnd::ParseAmpersand)(ent, &entChar) == 0) {   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                        entChar = 0x26;
                        curPos = entPos;
                    }
                    CTextureFont* pf = layout.font;
                    layout.curWidth += (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)entChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                    if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                        int h = pf->GetHeight();
                        if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();
                        (((CXStr*)&layout.line)->*(void (CXStr::*)(unsigned short))&CXStr::operator+=)((short)entChar);   // cast kept on purpose (measured): it picks the unsigned short overload; without it the overloaded CXStr::operator+= cannot be picked (C2568)
                    } else {
                        int w = (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)entChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                        int* plb = &lastBreak;
                        int prev = *plb;
                        layout.curWidth -= w;
                        if (layout.f54 < prev) {
                            entPos = prev;                 // entPos carries prev
                            int t2 = curPos - entPos;
                            int n;
                            if (layout.line.rep) n = ((int*)layout.line.rep)[2]; else n = 0;
                            (((CXStr*)&layout.line)->*(void (CXStr::*)(const CXStrM&))(CXStr& (CXStr::*)(const CXStr&))&CXStr::operator=)((((CXStr*)&layout.line)->*(CXStrM (CXStr::*)(int))&CXStr::Left)(n - t2));   // casts kept on purpose (measured): without them the argument types do not match the declaration (C2664); the value does not convert to this type (C2440)
                        } else {
                            entPos = entPos - 1;
                        }
                        curPos = entPos;
                        ((::CStmlWnd*)this)->AddTextPieceToLine((SParseVariables*)(&layout));   // 0x00581250
                        ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                        ((::CStmlWnd*)this)->ResetTempVariablesForNewLine((SParseVariables*)(&layout));   // 0x00582580
                        ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    }
                } else {
                    CTextureFont* pf = layout.font;
                    layout.curWidth += (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)curChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                    (((CXStr*)&layout.line)->*(void (CXStr::*)(unsigned short))&CXStr::operator+=)(sc);   // cast kept on purpose (measured): it picks the unsigned short overload; without it the overloaded CXStr::operator+= cannot be picked (C2568)
                    if (layout.curWidth < layout.maxWidth || noWrap != 0) {
                        int h = pf->GetHeight();
                        if (layout.lineHeight <= h) layout.lineHeight = pf->GetHeight();
                        if (GetLocaleIndex() == 6 && GetLocaleIndex() == 3) {   // 0x00435f22
                            lastBreak = curPos;
                            goto LAB_00583fd4;
                        }
                    } else {
                        int w = (pf->*(int (CTextureFont::*)(char))&CTextureFont::GetWidth)((char)curChar);   // 0x005a4870; cast kept on purpose (measured): without it the code differs
                        layout.curWidth -= w;                 // subtract first
                        int* plb = &lastBreak;
                        int prev;                             // prev is read inside the taken arm
                        if (layout.f54 < lastBreak) {
                            prev = *plb;
                            int t2 = curPos - prev;           // t2 before n
                            int n;
                            if (layout.line.rep) n = ((int*)layout.line.rep)[2]; else n = 0;
                            (((CXStr*)&layout.line)->*(void (CXStr::*)(const CXStrM&))(CXStr& (CXStr::*)(const CXStr&))&CXStr::operator=)((((CXStr*)&layout.line)->*(CXStrM (CXStr::*)(int))&CXStr::Left)(n - t2));   // casts kept on purpose (measured): without them the argument types do not match the declaration (C2664); the value does not convert to this type (C2440)
                            curPos = prev;
                        } else {
                            curPos = curPos - 1;
                        }
                        ((::CStmlWnd*)this)->AddTextPieceToLine((SParseVariables*)(&layout));   // 0x00581250
                        ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0
                        ((::CStmlWnd*)this)->ResetTempVariablesForNewLine((SParseVariables*)(&layout));   // 0x00582580
                        ((::CStmlWnd*)this)->InitializeTextPiece((SParseVariables*)(&layout), (StackClass<SFontTag>*)(&fontStack), 0, (StackClass<int>*)(&colorStack));   // 0x00581160
                        (((::CStmlWnd*)this)->*(void (::CStmlWnd::*)(Layout*, char))&::CStmlWnd::InitializeTextLine)(&layout, (char)curPos);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    }
                }
            }
            (void)startPos;
            curChar = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(int*, CXStr))&::CStmlWnd::GetNextChar)(&curPos, text);   // cast kept on purpose (measured): without it the code differs
        } while (curPos < dv.textLen);
    }

    if (layout.line.rep != 0 && ((int*)layout.line.rep)[2] != 0) ((::CStmlWnd*)this)->AddTextPieceToLine((SParseVariables*)(&layout));   // 0x00581250
    if (0 < layout.arr.count) ((::CStmlWnd*)this)->AddNewTextLine((SParseVariables*)&layout, lines);   // 0x005812d0

    return RetStr(layout.f58, layout.f4c);
}
}
#pragma optimize("", on)
#pragma optimize("t", on)

// Left on purpose (measured): the rows' and widths' page indexing (typed: a row is HT40, a width an int) is written as
// macros, as the original emits this 2D index math inline at every use; as inline functions (the same indexing) ParseSTMLTable is
// 0x13E0 bytes instead of 0x15E0.
#define rowAddr(t, row) \
    (&((HT40**)(t)->Pages)[(row) >> (t)->PageShift][(t)->PageMask & (unsigned)(row)])
#define cellAddr(rA, col) \
    (&((ArrayClass2<STempTableCell>*)(rA))->Pages[(col) >> ((ArrayClass2<STempTableCell>*)(rA))->PageShift] \
                                                     [((ArrayClass2<STempTableCell>*)(rA))->PageMask & (col)])
#define wElem(t, idx) \
    (&((int**)(t)->Pages)[(idx) >> (t)->PageShift][(t)->PageMask & (unsigned)(idx)])

// Left on purpose (measured): the int view as a macro; as a local (int* tableInfo = (int*)parseVariables)
// this function's section is 0x1600 bytes, not 0x15E0 (its inline-budget weight: the note at the top of this file).
#define tableInfo ((int*)parseVariables)   // the parse state as ints, as written at the end
void CStmlWnd::ParseSTMLTable(CXStr sourceText, int* position, CXStr attributes, SParseVariables* parseVariables)   // 0x00584540
{
    BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this); BurnTablesAlloc(this);   // 0x00584540; 20 x Burn spend VC6's per-function inline budget (measured on ArrayClass2.h, with the weights in ContB1() / ContB2() and the four before the pass-2 cell): the five page-size inits stay CALLs of 0x00592840, Assure inlines, and the three deepest ??_E sites (the cell page, the table's two) are declined into CALLs as in the original
    int    col = -1;
    int    row = -1;
    int    r = 0;           // ordinal below tbl: mask wins the AND dest
    int    c = 0;
    struct Tables tbl;      // (struct: CStmlWnd's member Tables hides the type name here) rows = tbl.a, widths = tbl.b
#define rows tbl.a
#define widths tbl.b
    int    maxRowCount = 0;
    int    srcLen = 0;
    char   done;
    int    pos;
    // attrName/attrVal are now block-scoped objects in each attribute loop
    unsigned short curCh;

    done = 0;
    srcLen = sourceText.rep ? ((int*)sourceText.rep)[2] : 0;
    STable   dp(0);
#define cont dp.cont

    this->ParseSTMLTableAttributes(*(CXStr*)&(attributes), (STable*)(&cont)); // 0x00585cf0

    (this->*(unsigned short (CStmlWnd::*)(int*, CXStrI))&CStmlWnd::GetNextChar)(position, sourceText);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
    while (*position < srcLen && done == 0) {
        {
            unsigned short charCode = (this->*(unsigned short (CStmlWnd::*)(int, CXStrI))&CStmlWnd::GetThisChar)(*position, sourceText);   // 0x00582640; cast kept on purpose (measured): without it the code differs
            if (charCode == 0x3c) {
                CXStrO tagStream;
                (this->*(unsigned short (CStmlWnd::*)(int*, CXStrI))&CStmlWnd::GetNextChar)(position, sourceText);   // 0x005825b0; cast kept on purpose (measured): without it the code differs
                this->FastForwardToEndOfTag(*(CXStr*)&(sourceText), (CXStr*)(&tagStream), position, 0x3e); // 0x00582250
                CXStrO tagName; pos = 0;
                (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, CheckFunc, int))&::CStmlWnd::GetNextTagPiece)(*(CXStr*)&tagStream, &tagName, &pos, (CheckFunc)::CStmlWnd::IsCharacterNotASpaceAndNotNULL, 1);   // 0x00584130; 0x00582090 (was CStmlWnd_l::ParseTagContent); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

                if (tagName.rep == 0 || ((int*)tagName.rep)[2] <= 0) goto openTag;
                {
                    char first = ((int*)tagName.rep)[3] == 0 ? *(char*)(tagName.rep + 5)
                                                     : (char)((CXStr*)(&tagName))->GetChar(0); // 0x00576210
                    if (first != '/') goto openTag;
                }
                goto closingChain;
openTag:
                {
                    if (((CXStr*)(&tagName))->operator==((unsigned char*)("TR")) != 0) {  // IS TR (nonzero == equal); 0x006101c0
                        row = row + 1;
                        if (rows.Count <= row) {
                            int nc = rows.Count + 1;
                            ((HashTabOfHT40*)&rows)->resizeHashTableForNewSize(nc);   // 0x005896d0
                            if (rows.Pages != 0) rows.Count = nc;
                        }
                        if (row >= 1 && row < rows.Count) {
                            maxRowCount = maxRowCount > rowAddr(&rows, row - 1)->Cells.Count
                                        ? maxRowCount
                                        : rows.CellCount(row - 1);
                        }
                        col = -1;
                        curCh = this->FastForwardPastSpaces(*(CXStr*)&tagStream, &pos);   // 0x00581f30
                        while (1) {
                            int n = tagStream.rep != 0 ? ((int*)tagStream.rep)[2] : 0;
                            if (pos >= n) break;
                            int isws = iswspace(curCh);  // 0x005ca2d1
                            while (isws == 0 && (short)curCh != 0) {
                                {
                                CXStrO attrName; CXStrO attrVal;
                                curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, CheckFunc, int))&::CStmlWnd::GetNextTagPiece)(*(CXStr*)&tagStream, &attrName, &pos, (CheckFunc)::CStmlWnd::IsCharacterNotEquals, 1);   // 0x00584120; 0x00582090 (was CStmlWnd_l::ParseTagContent); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                if (((CXStr*)(&attrName))->operator==((unsigned char*)("BGCOLOR")) != 0) {  // BGCOLOR; 0x0062ab2c
                                    unsigned long colorv = (unsigned long)this->BGColor;
                                    curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(*(CXStr*)&tagStream, &attrVal, &pos, 1);   // 0x005821b0 (was CStmlWnd_l::FastForwardPastQuotesAndGetNextTagPiece); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    this->ParseTagColor(*(CXStr*)&(attrVal), &colorv); // 0x00581650
                                    ((HT40*)rows.At(row))->BGColor = (int)colorv;
                                }
                                }
                                isws = iswspace(curCh);  // 0x005ca2d1
                            }
                            pos = pos + 1;
                            curCh = ((CXStr*)&tagStream)->GetUnicode(pos);   // 0x005762c0
                        }
                    } else {
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("TD")) == 0 &&   // 0x0062ac30
                            ((CXStr*)(&tagName))->operator==((unsigned char*)("TH")) == 0) {   // neither TD nor TH; 0x0062ac2c
                            if (((CXStr*)(&tagName))->operator==((unsigned char*)("COLGROUP")) != 0) goto tagDone;  // COLGROUP; 0x0062ac20
                            if (((CXStr*)(&tagName))->operator==((unsigned char*)("COL")) != 0) goto tagDone;  // COL; 0x0062ac1c
                            if (((CXStr*)(&tagName))->operator==((unsigned char*)("TBODY")) != 0) goto tagDone;  // TBODY; 0x0062ac14
                            if (((CXStr*)(&tagName))->operator==((unsigned char*)("THEAD")) != 0) goto tagDone;  // THEAD; 0x0062ac0c
                            if (((CXStr*)(&tagName))->operator==((unsigned char*)("TFOOT")) != 0) goto tagDone;  // TFOOT; 0x0062ac04
                            if (((CXStr*)(&tagName))->operator==((unsigned char*)("CAPTION")) != 0) goto tagDone;  // CAPTION; 0x0062abfc
                            if (row >= 0 && col >= 0 && row < rows.Count) {
                                ArrayClass2<STempTableCell>* rA = (ArrayClass2<STempTableCell>*)rows.At(row);
                                if (col < rA->Count) {
                                    cellAddr(rA, col)->Unknown00.operator+=((char)0x3c);   // 0x00577430
                                    cellAddr(rows.At(row), col)->Unknown00.operator+=(*(CXStr*)&tagStream);   // 0x005770d0
                                    cellAddr(rows.At(row), col)->Unknown00.operator+=((char)0x3e);   // 0x00577430
                                }
                            }
                            goto tagDone;
                        } else {
                            ArrayClass2<STempTableCell>* rA = (ArrayClass2<STempTableCell>*)rows.At(row);
                            int nc = rA->Count + 1;
                            rA->Assure(nc);   // 0x005894a0
                            if (rA->Pages != 0) rA->Count = nc;
                            rA = (ArrayClass2<STempTableCell>*)rows.At(row);
                            int rB = (int)rA;
                            for (;;) {
                                col = col + 1;
                                if (col >= rA->Count) { if (rB < 0x10) goto fcEnd; goto fcEnd; }
                                if (cellAddr(rB, col)->Unknown1C == -1) break;
                                // Left on purpose (measured, again on ArrayClass2.h): the second test reads the cell through q, a pointer one int into the row's
                                // ArrayClass2<STempTableCell> (q[0] PageMask, q[1] PageShift, q[2] Pages; its +0x20 is the cell's Unknown20). As
                                // cellAddr(rB, col)->Unknown20 or cellAddr(rA, col)->Unknown20 the function is 5328 bytes instead of 5600.
                                int* q = (int*)rB + 1;
                                if (*(int*)(*(int*)(q[2] + (col >> q[1]) * 4) + (int)((unsigned)q[0] & (unsigned)col) * 0x28 + 0x20) == -1) break;
                                rB = (int)rA;
                            }
fcEnd:
                            curCh = this->FastForwardPastSpaces(*(CXStr*)&tagStream, &pos);   // 0x00581f30
                            while (1) {
                                int n = tagStream.rep != 0 ? ((int*)tagStream.rep)[2] : 0;
                                if (pos >= n) break;
                                while (iswspace(curCh) == 0 && (short)curCh != 0) {  // 0x005ca2d1; iswspace in the loop condition (the compiler rotates it), no named local
                                    {
                                    CXStrO attrName; CXStrO attrVal;
                                    curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, CheckFunc, int))&::CStmlWnd::GetNextTagPiece)(*(CXStr*)&tagStream, &attrName, &pos, (CheckFunc)::CStmlWnd::IsCharacterNotEquals, 1);   // 0x00584120; 0x00582090 (was CStmlWnd_l::ParseTagContent); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                    if (((CXStr*)(&attrName))->operator==((unsigned char*)("ROWSPAN")) != 0) {        // ROWSPAN; 0x0062abf4
                                        curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(*(CXStr*)&tagStream, &attrVal, &pos, 1);   // 0x005821b0 (was CStmlWnd_l::FastForwardPastQuotesAndGetNextTagPiece); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        int rowspan = atoi(((CXStr*)&attrVal)->operator char*());  // 0x005c67f6
                                        cellAddr(rows.At(row), col)->Unknown0C = rowspan;
                                        int colspan = cellAddr(rows.At(row), col)->Unknown10;
                                        if (rowspan > 1) {
                                            if (rows.Count < row + rowspan + 1) { ((HashTabOfHT40*)&rows)->resizeHashTableForNewSize(row + rowspan + 1); if (rows.Pages) rows.Count = row + rowspan + 1; }   // 0x005896d0
                                            if (1 < rowspan) {
                                                int pr = row + 1;
                                                int rem = rowspan - 1;
                                                do {
                                                    ArrayClass2<STempTableCell>* rr = (ArrayClass2<STempTableCell>*)rows.At(pr);
                                                    if (rr->Count < colspan + col + 1) { rr->Assure(colspan + col + 1); if (rr->Pages) rr->Count = colspan + col + 1; }   // 0x005894a0
                                                    if (colspan > 0) {
                                                        int cc = col;
                                                        int k = colspan;
                                                        do {
                                                            cellAddr(rows.At(pr), cc)->Unknown1C = row;
                                                            cellAddr(rows.At(pr), cc)->Unknown20 = col;
                                                            cc++;
                                                            k--;
                                                        } while (k != 0);
                                                    }
                                                    pr++; rem--;
                                                } while (rem != 0);
                                            }
                                        }
                                    } else if (((CXStr*)(&attrName))->operator==((unsigned char*)("COLSPAN")) != 0) { // COLSPAN; 0x0062abec
                                        curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(*(CXStr*)&tagStream, &attrVal, &pos, 1);   // 0x005821b0 (was CStmlWnd_l::FastForwardPastQuotesAndGetNextTagPiece); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        int colspan = atoi(((CXStr*)&attrVal)->operator char*());  // 0x005c67f6
                                        cellAddr(rows.At(row), col)->Unknown10 = colspan;
                                        int rowspan = cellAddr(rows.At(row), col)->Unknown0C;
                                        if (colspan > 1) {
                                            if (rows.Count < rowspan + row + 1) { ((HashTabOfHT40*)&rows)->resizeHashTableForNewSize(rowspan + row + 1); if (rows.Pages) rows.Count = rowspan + row + 1; }   // 0x005896d0
                                            if (rowspan > 0) {
                                                int pr = row;
                                                int rem = rowspan;
                                                do {
                                                    ArrayClass2<STempTableCell>* rr = (ArrayClass2<STempTableCell>*)rows.At(pr);
                                                    if (rr->Count < colspan + col + 1) { rr->Assure(colspan + col + 1); if (rr->Pages) rr->Count = colspan + col + 1; }   // 0x005894a0
                                                    if (1 < colspan) {
                                                        int cc = col + 1;
                                                        int k = colspan - 1;
                                                        do {
                                                            cellAddr(rows.At(pr), cc)->Unknown1C = row;
                                                            cellAddr(rows.At(pr), cc)->Unknown20 = col;
                                                            cc++;
                                                            k--;
                                                        } while (k != 0);
                                                    }
                                                    pr++; rem--;
                                                } while (rem != 0);
                                            }
                                        }
                                    } else if (((CXStr*)(&attrName))->operator==((unsigned char*)("WIDTH")) != 0) { // WIDTH; 0x0062abe4
                                        curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(*(CXStr*)&tagStream, &attrVal, &pos, 1);   // 0x005821b0 (was CStmlWnd_l::FastForwardPastQuotesAndGetNextTagPiece); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        STempTableCell* cA = cellAddr(rows.At(row), col);
                                        cA->Unknown14 = atoi(((CXStr*)&attrVal)->operator char*());  // 0x005c67f6
                                    } else if (((CXStr*)(&attrName))->operator==((unsigned char*)("HEIGHT")) != 0) { // HEIGHT; 0x0062abdc
                                        curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(*(CXStr*)&tagStream, &attrVal, &pos, 1);   // 0x005821b0 (was CStmlWnd_l::FastForwardPastQuotesAndGetNextTagPiece); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        STempTableCell* cA = cellAddr(rows.At(row), col);
                                        cA->Unknown18 = atoi(((CXStr*)&attrVal)->operator char*());  // 0x005c67f6
                                    } else if (((CXStr*)(&attrName))->operator==((unsigned char*)("BGCOLOR")) != 0) {  // BGCOLOR; 0x0062ab2c
                                        unsigned long colorv = (unsigned long)this->BGColor;
                                        curCh = (((::CStmlWnd*)this)->*(int (::CStmlWnd::*)(CXStr, CXStrNd*, int*, int))&::CStmlWnd::FastForwardPastQuotesAndGetNextTagPiece)(*(CXStr*)&tagStream, &attrVal, &pos, 1);   // 0x005821b0 (was CStmlWnd_l::FastForwardPastQuotesAndGetNextTagPiece); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                        this->ParseTagColor(*(CXStr*)&(attrVal), &colorv); // 0x00581650
                                        cellAddr(rows.At(row), col)->Unknown24 = (int)colorv;
                                    }
                                    }
                                }
                                pos = pos + 1;
                                curCh = ((CXStr*)&tagStream)->GetUnicode(pos);   // 0x005762c0
                            }
                        }
                    }
                }
                goto tagDone;
closingChain:
                {
                    {
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/TABLE")) != 0) {         // /TABLE; 0x0062ac6c
                            done = 1; *position -= 1;
                            goto tagDone;
                        }
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/TH")) != 0) goto tagDone;  // /TH; 0x0062ac68
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/TD")) != 0) goto tagDone;  // /TD; 0x0062ac64
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/COLGROUP")) != 0) goto tagDone;  // /COLGROUP; 0x0062ac58
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/TBODY")) != 0) goto tagDone;  // /TBODY; 0x0062ac50
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/THEAD")) != 0) goto tagDone;  // /THEAD; 0x0062ac48
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/TFOOT")) != 0) goto tagDone;  // /TFOOT; 0x0062ac40
                        if (((CXStr*)(&tagName))->operator==((unsigned char*)("/CAPTION")) != 0) goto tagDone;  // /CAPTION; 0x0062ac34
                        if (row >= 0 && col >= 0 && row < rows.Count) {
                            ArrayClass2<STempTableCell>* rA = (ArrayClass2<STempTableCell>*)rows.At(row);
                            if (col < rA->Count) {
                                cellAddr(rA, col)->Unknown00.operator+=((char)0x3c);   // 0x00577430
                                cellAddr(rows.At(row), col)->Unknown00.operator+=(*(CXStr*)&tagStream);   // 0x005770d0
                                cellAddr(rows.At(row), col)->Unknown00.operator+=((char)0x3e);   // 0x00577430
                            }
                        }
                    }
                }
tagDone:
                ;
            } else {
                if (row >= 0 && col >= 0 && row < rows.Count) {
                    ArrayClass2<STempTableCell>* rA = (ArrayClass2<STempTableCell>*)rows.At(row);
                    if (col < rA->Count) {
                        cellAddr(rA, col)->Unknown00.operator+=(charCode); // 0x005774c0
                    }
                }
            }
            *position = *position + 1;
        }
    }

    // ---- pad the widths table out to the widest row ----
    {
        int cnt = rowAddr(&rows, row)->Cells.Count;
        int n = maxRowCount > cnt ? maxRowCount : cnt;
        if (n > 0) {
            int m = n;
            do { int neg = -1; ((ArrayClass2<int>*)&widths)->SetElementIdx(widths.Count, neg); m = m - 1; } while (m != 0);   // 0x005c5de0
        }
    }

    // ---- pass 1: measure each cell, grow row height and column width --
    int nr;   // one nr for pass 1 and pass 2 (the original homes both at -0x1c)
    {
        r = 0;
        if (rows.Count > 0) {
            do {
                nr = r + 1;
                ((HashTabOfHE28*)&cont)->resizeHashTableForNewIndex(nr);   // 0x005899c0
                if (cont.Pages) cont.Count = nr;
                c = 0;
                if (rowAddr(&rows, r)->Cells.Count > 0) {
                    do {
                        {
                        ContB1 cbuild;
                        CSize out88;
                        ArrayClass2<STempTableCell>* rA1 = (ArrayClass2<STempTableCell>*)rows.At(r);
                        STempTableCell* cA1 = cellAddr(rA1, c);
                        int* m = (this->*(int* (CStmlWnd::*)(CSize*, CXStr, SoeArr*, CRect, int))&CStmlWnd::ParseSTML)(&out88, cA1->Unknown00,   // 0x005826a0 (was CStmlWnd_l::ParseSTML); cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                                                 &cbuild.arr, CRect(0, 0, 0, 0), 0x10000);
                        // the ParseSTML 0x005826a0 result as one 8-byte local, as the original keeps it
                        CSize sz = *(CSize*)m;
                        int* pw = &rowAddr(&rows, r)->Height;
                        *pw = *pw > sz.cy + 2 ? *pw : sz.cy + 2;
                        int* pc = wElem(&widths, c);
                        *pc = *pc > sz.cx + 8 ? *pc : sz.cx + 8;
                        }
                        c = c + 1;
                    } while (c < rowAddr(&rows, r)->Cells.Count);
                }
                r = nr;
            } while (r < rows.Count);
        }
    }

    // ---- pass 2: build the container --
    int totalH = 0;
    int maxW = 0;
    {
        r = 0;
        if (rows.Count > 0) {
            do {
                int rowW = 0;
                nr = r + 1;
                ((HashTabOfHE28*)&cont)->resizeHashTableForNewIndex(nr);   // 0x005899c0
                if (cont.Pages) cont.Count = nr;
                c = 0;
                if (rowAddr(&rows, r)->Cells.Count > 0) {
                    do {
                        {
                        BurnContCount(&cont); BurnContCount(&cont); BurnContCount(&cont); BurnContCount(&cont);   // inline-budget weight on a stack object (measured): with it and ContB2()'s weight the pass-2 cell's Init is a CALL as in the original; the same four weights on the window instead (a one-store Burn on this) give 5360 bytes (the inline budget changes: ??_E calls 3 -> 1)
                        ContB2 cbuild;
                        STempTableCell* cA = cellAddr(&rowAddr(&rows, r)->Cells, c);
                        CSize out90;
                        (this->*(int* (CStmlWnd::*)(CSize*, CXStr, SoeArr*, CRect, int))&CStmlWnd::ParseSTML)(&out90, cA->Unknown00, &cbuild.arr,   // 0x005826a0 (was CStmlWnd_l::ParseSTML); cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                                        CRect(0, 0, ((ArrayClass2<int>*)&widths)->GetElementRefIdx((unsigned)c),   // 0x00591cd0
                                              ((HT40*)((HT3*)&rows)->GetElementRefIdx((unsigned)r))->Height), 0);   // 0x005898b0 (its link name returns the row's address as an int)
                        *(Rect4*)&cbuild.rectLeft = Rect4(0, 0, *wElem(&widths, c), rowAddr(&rows, r)->Height);
                        ArrayClass2<Cont>* elem = &((ArrayClass2<Cont>**)cont.Pages)[r >> cont.PageShift][cont.PageMask & r];
                        int k = elem->Count;
                        if (k >= 0) {
                            ((HashTabOfHT44*)elem)->resizeHashTableBuckets((k + 1));   // 0x0058ad00
                            if (elem->Valid) elem->Count = k + 1;
                            if (elem->Valid) {
                                Cont* slot = &elem->Pages[k >> elem->PageShift][elem->PageMask & k];
                                (((StyledTextHashTable*)&slot->arr)->*(int (StyledTextHashTable::*)(SoeArr*))&StyledTextHashTable::CopyFrom)(&cbuild.arr);   // 0x0058a9c0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                                slot->rectLeft = cbuild.rectLeft;
                                slot->rectTop = cbuild.rectTop;
                                slot->rectRight = cbuild.rectRight;
                                slot->nine_c = cbuild.nine_c;
                            }
                        }
                        rowW = rowW + *wElem(&widths, c);
                        }
                        c = c + 1;
                    } while (c < rowAddr(&rows, r)->Cells.Count);
                }
                totalH = totalH + rowAddr(&rows, r)->Height;
                if (maxW <= rowW) maxW = rowW;
                r = nr;
            } while (r < rows.Count);
        }
    }

    // ---- store the container into the window element array ----
    int f = this->Tables.count; tableInfo[0xd] = f;
    this->Tables.Add(&cont.PageSize);   // m_TableArray.Add(table) -- was the written-out grow block with ((ArrayContainer*)(Elem*)this->f140)->cleanupStmlElement(3) x2 (the hand-written ??_E 0x0058a080); now CALLs of the compiler-generated ??_ESTable (0x0058a080)

    tableInfo[1] = maxW + tableInfo[1];
    tableInfo[0] = tableInfo[0] > totalH ? tableInfo[0] : totalH;
    this->AddTextPieceToLine(parseVariables); // 0x00581250
    AddNewTextLine(parseVariables, (ArrayClass2<STextLine>*)&this->StyledElements);   // 0x005812d0
    this->ResetTempVariablesForNewLine(parseVariables); // 0x00582580
    this->InitializeTextLine(parseVariables, *position); // 0x005811f0
    // tbl (widths then rows), sourceText, attributes destructors run here
}
#undef rows
#undef widths
#undef cont
#undef tableInfo
#pragma optimize("", on)

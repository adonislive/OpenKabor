// Left on purpose: ArrayClass2<STempTableRow>::GetElementRefIdx (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STempTableRow has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x005898b0 ArrayClass2<STempTableRow>::GetElementRefIdx (ArrayClass2.h's member), on the stand-in HT3: the address of row idx (its
// page, then its place in the page), returned as an int; ParseSTMLTable 0x00584540 reaches a row's cells through it
#pragma optimize("t", on)
// Left on purpose: see the note at the top of this file.
#include "ArrayClass2.h"
class STempTableCell;
struct HT40 { ArrayClass2<STempTableCell> Cells; int Unknown1C; int BGColor; int Height; };   // the table row (0x28), as ArrayClass2/0x005896d0
struct HT3 {   // ArrayClass2<STempTableRow> (ArrayClass2.h's field names) under the definer's link name
    int PageSize;
    int PageMask;
    int PageShift;
    HT40** Pages;
    int GetElementRefIdx(int idx);   // 0x005898b0
};
int HT3::GetElementRefIdx(int idx)   // 0x005898b0
{
    return (int)&Pages[idx >> PageShift][PageMask & idx];   // the row's address (the link name returns it as an int)
}
// Link-steering item, NOT recovered source: eqgame's run after
// this function starts with ~ArrayClass2<stub_destroyStyledTextElementsArray> (ArrayClass2.h, Reset inline), then ~ContArr (the
// twin key below). An implicit instantiation would come at the end of the file, after the key, so the dtor is written here as an
// explicit specialization (ArrayClass2.h's body), made where written. The helper is never called (/OPT:REF drops it); at
// inline_depth(0) the dtor call stays a call. Element dtor declared only (0x00589460).
struct stub_destroyStyledTextElementsArray { char pad[0x1c]; ~stub_destroyStyledTextElementsArray(); };   // the 0x1c-byte element
template<> inline ArrayClass2<stub_destroyStyledTextElementsArray>::~ArrayClass2() { Reset(); }   // 0x005898e0 (ArrayClass2.h's body)
#pragma inline_depth(0)
void tu_context_005898b0_1(ArrayClass2<stub_destroyStyledTextElementsArray>* p) { p->ArrayClass2<stub_destroyStyledTextElementsArray>::~ArrayClass2(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
// Link-steering item, NOT recovered source: eqgame's 0x00589950 (after this
// file's function) is kept from ParseSTMLTable 0x00584540's object (class B1: that object needs the body). The same code under a
// name of its own makes this object emit an identical pick-any copy here; the identical-code fold keeps one (the final OBJECT_FIRST
// re-tune decides). The pointer makes VC6 emit the copy; /OPT:REF drops it.
struct HT_5ab670 { char pad[0x1c]; ~HT_5ab670(); };   // the 0x1c-byte element: dtor 0x0058a5a0 (??1HT_5ab670@@QAE@XZ)
// Link-steering item, NOT recovered source: dtor_ContArr_key carries the pick-any copy's code.
struct dtor_ContArr_key {   // 0x00589950's code (0x00584540's ~ContArr): an ArrayClass2 (ArrayClass2.h's field names) of HT_5ab670
    int PageSize; unsigned int PageMask; int PageShift; HT_5ab670** Pages; int Count; int PageCount; int Valid;
    void key();
};
inline void dtor_ContArr_key::key()
{
    int i = 0;
    if (PageCount > 0) do {
        HT_5ab670* p = Pages[i];
        delete[] p;
        i++;
    } while (i < PageCount);
    ::operator delete(Pages); Pages = 0; PageCount = 0; Count = 0;
}
__declspec(selectany) void (dtor_ContArr_key::*dtor_ContArr_key_ref)() = &dtor_ContArr_key::key;

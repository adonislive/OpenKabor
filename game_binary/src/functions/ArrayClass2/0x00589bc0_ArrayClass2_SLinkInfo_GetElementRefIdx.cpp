// Left on purpose: ArrayClass2<SLinkInfo>::GetElementRefIdx (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. SLinkInfo has no class definition in
// include/ (CStmlWnd.h only forward-declares it), so ArrayClass2.h's member cannot be instantiated for it yet.

// 0x00589bc0 ArrayClass2<SLinkInfo>::GetElementRefIdx (ArrayClass2.h's member), on the stand-in stub_0x00589bc0: the address of link
// key (its page, then its place in the page; 0x10 bytes each), returned as an int; DrawInRect 0x005862d0, HandleLButtonUpLinesInRect
// 0x00587a80 and GetCursorToDisplay 0x00588390 read CStmlWnd's LinkElements through it
#pragma optimize("t", on)
// Left on purpose: see the note at the top of this file.
struct SLinkInfo_bc0 { char d[0x10]; };   // the 0x10-byte link entry (ArrayClass2<SLinkInfo>'s element; this file reads none of its fields)
struct stub_0x00589bc0 {   // ArrayClass2<SLinkInfo> (ArrayClass2.h's field names) under the definer's link name
    int PageSize;              // +0x00
    unsigned int PageMask;     // +0x04
    int PageShift;             // +0x08
    SLinkInfo_bc0** Pages;     // +0x0c
    int GetElementRefIdx(int key);   // 0x00589bc0
};
int stub_0x00589bc0::GetElementRefIdx(int key) {   // 0x00589bc0
    int highBits = key >> PageShift;
    int lowBits = key & PageMask;
    return (int)&Pages[highBits][lowBits];   // the entry's address (the link name returns it as an int)
}
// Link-steering items, NOT recovered source: eqgame's next two
// functions, 0x00589bf0 and 0x00589c30, are copies kept from the CStmlWnd objects (class B1: those objects need the bodies). The same
// code under names of their own makes this object emit identical pick-any copies after its function; the link's identical-code fold
// then keeps one of each pair (the final OBJECT_FIRST re-tune decides). The pointers make VC6 emit the copies; /OPT:REF drops them.
struct STable { char pad[0x3c]; ~STable(); };                     // the 0x3c-byte element: dtor 0x00585c30 (??1STable@@QAE@XZ)
struct stub_0x0058a1c0 { char pad[0x14]; ~stub_0x0058a1c0(); };   // the 0x14-byte element: dtor 0x0058a1c0 (??1stub_0x0058a1c0@@QAE@XZ)
// Link-steering item, NOT recovered source (owner helper of the de-define row 0x00589bf0; replaces the twin
// dtor_SmallList_st_key): the real ~SmallList_st (CStmlWnd.h), its body as 0x00580f90 writes it, made out of line here right after
// this file's function by the never-called helper below (/OPT:REF drops it). With 0x00580f90's copy de-defined, this object's
// copy is the only one: at eqgame's place, no fold involved.
#include "CStmlWnd.h"
inline SmallList_st::~SmallList_st() {   // 0x00589bf0
    STable* arr = data;
    delete[] arr;
    data = 0;
    alloc = 0;
    count = 0;
}
#pragma inline_depth(0)
void tu_context_00589bc0_1(SmallList_st* p) { p->SmallList_st::~SmallList_st(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
// Left on purpose: a link-steering item, NOT recovered source -- 0x00589c30's code (~ArrayClass2<stub_0x0058a1c0>) under a name of its own;
// the selectany member pointer below makes this object emit it (the pattern of dtor_ArrayClass_SListWndColumn_key, ArrayClass/0x0057d260).
struct dtor_ArrayClass2_stub_0x0058a1c0_key {   // 0x00589c30's code (~ArrayClass2<stub_0x0058a1c0>: Reset inline)
    int PageSize; int PageMask; int PageShift; stub_0x0058a1c0** Pages; int Count; int PageCount; char Valid;   // ArrayClass2.h's field names
    void key();
};
inline void dtor_ArrayClass2_stub_0x0058a1c0_key::key()
{
    for (int i = 0; i < PageCount; i++)
        delete[] Pages[i];
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
__declspec(selectany) void (dtor_ArrayClass2_stub_0x0058a1c0_key::*dtor_ArrayClass2_stub_0x0058a1c0_key_ref)() = &dtor_ArrayClass2_stub_0x0058a1c0_key::key;
#pragma optimize("", on)

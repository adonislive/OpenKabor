// Left on purpose: ArrayClass2<STextLine>::GetElementRefIdx (this file's name), still defined on the file-local stand-in(s) below
// under the link name name_va.txt / ui_members.txt give it, which its callers also declare. STextLine has no class definition in
// include/ (CStmlWnd.h forward-declares only STextLine and STable), so ArrayClass2.h's member cannot be instantiated for it yet.
// 0x0058a230 ArrayClass2<STextLine>::GetElementRefIdx (ArrayClass2.h's member), on the stand-in HT_1c_t: the address of text line idx
// (0x1C bytes each), returned as an int; StripFirstSTMLLines 0x00586d70 and STable::operator= 0x0058a610 call it
#include "CXStr.h"   // for the link-steering items below; first, before any optimize pragma (as 0x00589ca0)
#pragma optimize("t", on)
// Link-steering item, NOT recovered source: eqgame's run before
// this function ends with ~stub_0x0058a1c0 (EH). Its owner 0x0058a140 cannot carry it (its ctor's unwind sees the members, the
// dtor's sees a head sub-object -- measured), so the next file makes it BEFORE its main: the code is placed by /ORDER, and the EH
// funclet / FuncInfo land with this object, after 0x0058a140's (eqgame's order). The element as 0x00589ca0 declares it. The
// helper is never called (/OPT:REF drops it); at inline_depth(0) the explicit dtor stays a call.
class Head_1c0 {   // +0, 16 B: its dtor (0x005841e0) destroys the CXStr at +8 -- the element dtor's unwind
public:
    char pad[8];
    CXStr str1;
    char gap[0x10 - 0x0c];
};
struct stub_0x0058a1c0 {   // the definer SHistoryElement/0x0058a1c0's layout (as 0x00589ca0)
    Head_1c0 head;   // +0 (pad, str1 @8, gap)
    CXStr str2;      // +0x10
    ~stub_0x0058a1c0() {}   // 0x0058a1c0
};
#pragma inline_depth(0)
void tu_context_0058a230_1(stub_0x0058a1c0* p) { p->stub_0x0058a1c0::~stub_0x0058a1c0(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
// Left on purpose: see the note at the top of this file.
struct STextLine_a230 { char d[0x1c]; };   // the 0x1c-byte text line (this file reads none of its fields)
struct HT_1c_t {   // ArrayClass2<STextLine> (ArrayClass2.h's field names) under the definer's link name
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    STextLine_a230** Pages;
    int GetElementRefIdx(int idx);   // 0x0058a230
};
int HT_1c_t::GetElementRefIdx(int idx)   // 0x0058a230
{
    int shifted = idx >> PageShift;
    unsigned int masked = PageMask & idx;
    return (int)&Pages[shifted][masked];   // the line's address (the link name returns it as an int)
}
#pragma optimize("", on)
// Link-steering item, NOT recovered source: eqgame's run after
// this function holds ~ArrayClass2<CXStr> (ArrayClass2.h). The helper is never called (/OPT:REF drops it); at inline_depth(0) the
// dtor call stays a call; the template member is instantiated at the end of the file under the state there, so the file now
// ends in "t" (eqgame's /Ot copy).
#pragma optimize("t", on)
#include "ArrayClass2.h"
#pragma inline_depth(0)
void tu_context_0058a230_2(ArrayClass2<CXStr>* p) { p->ArrayClass2<CXStr>::~ArrayClass2(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()

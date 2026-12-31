// 0x00592490 ArrayClass2<CXMLSOMCursor>::GetElementRefIdx -- the element at an index (page index >> shift, slot index & mask)
#pragma optimize("t", on)
#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"

// 0x00592490
template<> inline CXMLSOMCursor& ArrayClass2<CXMLSOMCursor>::GetElementRefIdx(int index) const   // 0x00592490 (inline: pick-any, like its callers' copies)
{
    return Pages[index >> PageShift][PageMask & index];
}

// Link-steering items, NOT recovered source: the same code under a name of its own is this UI member's
// /INCLUDE key (a unique CODE symbol, so the definer loads); ICF folds it with the copy above. The two pointers make this object emit
// both copies; nothing references them, so /OPT:REF drops them (no data in the exe)
// Left on purpose: a link-steering item -- see the note above.
struct GetElementRefIdx_ArrayClass2_CXMLSOMCursor_key : ArrayClass2<CXMLSOMCursor> {
    CXMLSOMCursor& key(int index) { return Pages[index >> PageShift][PageMask & index]; }
};
__declspec(selectany) CXMLSOMCursor& (ArrayClass2<CXMLSOMCursor>::*ArrayClass2_CXMLSOMCursor_GetElementRefIdx_ref)(int) const = &ArrayClass2<CXMLSOMCursor>::GetElementRefIdx;   // 0x00592490
__declspec(selectany) CXMLSOMCursor& (GetElementRefIdx_ArrayClass2_CXMLSOMCursor_key::*GetElementRefIdx_ArrayClass2_CXMLSOMCursor_key_ref)(int) = &GetElementRefIdx_ArrayClass2_CXMLSOMCursor_key::key;
#pragma optimize("", on)

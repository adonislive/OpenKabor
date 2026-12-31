
// 0x0059cea0 ArrayClass<CXStr>::~ArrayClass (PPC), the keeper of its fold group (the note below; our earlier name: clearArrayAndFreeStrings)

#include "CXStr.h"

// Left on purpose: 0x0059cea0 is the keeper of the fold group at this address: ArrayClass<CXStr>'s dtor,
// compiler-made in CSidlManager's ctor and dtor and CStmlReport::CreateReport, whose copies dedefine.txt (rows 680-683) redirects
// onto this one -- a link-steering helper, not recovered source.
struct FreeArray_t {   // ArrayClass<CXStr> (ArrayClass.h's field names) under the keeper's link name
    CXStr* data;   // +0x00
    int count;     // +0x04
    int alloc;     // +0x08
    char flag;     // +0x0C
    void FreeArray();   // 0x0059cea0
};

#pragma optimize("t", on)
inline void FreeArray_t::FreeArray()   // 0x0059cea0; V-D: the body inline, so its out-of-line copy is pick-any and can fold with
{                                         // the ArrayClass<CXStr> dtor group; emitted through the helper below
    if (data)
        delete[] data;   // /Ot expands it: destroy-array helper 0x005c64b0 with ~CXStr 0x00402247, operator delete 0x005c63b3
    data = 0;
    alloc = 0;
    count = 0;
}
#pragma inline_depth(0)
void tu_context_0059cea0(FreeArray_t* f) { f->FreeArray(); }   // 0x0059cea0; V-D: emits the inline body out of line (REF drops the helper)
#pragma inline_depth()
#pragma optimize("", on)

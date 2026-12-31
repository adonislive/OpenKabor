
class CXStr;
#include "ArrayClass2.h"   // the real template (object-equal; was a local declaration of it: 0x00578880)
// 0x00592f70 a function that calls ArrayClass2<CXStr>::Assure 0x00578880 with its argument, on the stand-in HashTbl2::resizeHashTable
// (its name waits on the code); ArrayClass2<CXMLSOMElementType>::SetElementIdx 0x00592d40 empties an element type's strings with it
// (Assure 0x00578880 with 0) before their copy
#pragma optimize("t", on)
// Left on purpose: HashTbl2 is ArrayClass2<CXStr> (ArrayClass2.h's field names) under the link name this definer has
// (?resizeHashTable@HashTbl2@@QAEXH@Z, name_va.txt): ArrayClass2.h declares no such member, so the body cannot be defined on the template.
struct HashTbl2 {
    int   PageSize;   // +0x00
    int   PageMask;   // +0x04
    int   PageShift;  // +0x08
    CXStr** Pages;    // +0x0C
    int   Count;      // +0x10
    int   PageCount;  // +0x14
    bool  Valid;      // +0x18
    void resizeHashTable(int newSize);   // 0x00592f70
};

void HashTbl2::resizeHashTable(int newSize)   // 0x00592f70
{
    ((ArrayClass2<CXStr>*)this)->Assure(newSize); // 0x00578880
    if (Pages != 0) {
        Count = newSize;
    }
}

// 0x00591cb0 ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable
// (on ArrayClass2.h's fields -- was the view HashTbl of this and a local copy of the template's declaration)
#pragma optimize("t", on)
class CXMLSOMCursor;
#include "ArrayClass2.h"

// 0x00591cb0: name chosen for this project (not attested)
template<> void ArrayClass2<CXMLSOMCursor>::CXMLSOMNode_resizeHashTable(int newSize)   // 0x00591cb0
{
    Assure(newSize);   // 0x00592130
    if (Pages != 0) {
        Count = newSize;
    }
}

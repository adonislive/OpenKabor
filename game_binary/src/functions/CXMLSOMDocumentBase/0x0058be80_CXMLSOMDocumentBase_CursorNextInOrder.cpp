// 0x0058be80 CXMLSOMDocumentBase::CursorNextInOrder (Mac, MMOBUGS bool CursorNextInOrder()): the next node in document order: the
// first child (CursorPush 0x0058bbd0), else the next sibling (CursorNextSibling 0x0058bdd0), else up (CursorPop 0x0058bda0) until a
// parent has a next sibling; 0 at the end
// Source shape: three separate return 1 statements, as eqgame has them
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::CursorNextInOrder()   // 0x0058be80
{
    if (CursorPush())           // 0x0058bbd0
        return 1;
    if (CursorNextSibling())    // 0x0058bdd0
        return 1;
    while (CursorPop()) {       // 0x0058bda0
        if (CursorNextSibling())
            return 1;
    }
    return 0;
}

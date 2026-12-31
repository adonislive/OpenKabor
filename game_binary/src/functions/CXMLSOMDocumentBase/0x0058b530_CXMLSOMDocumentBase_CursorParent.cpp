#pragma optimize("t", on)
// 0x0058b530 CXMLSOMDocumentBase::CursorParent (MMOBUGS CXMLSOMCursor& CursorParent()): the cursor stack's second-to-last element,
// the current cursor's parent
#include "CXMLSOMDocumentBase.h"
CXMLSOMCursor& CXMLSOMDocumentBase::CursorParent()   // 0x0058b530
{
    int idx = CursorStack.Count - 2;
    int shifted = idx >> CursorStack.PageShift;
    unsigned int masked = CursorStack.PageMask & idx;
    return CursorStack.Pages[shifted][masked];
}

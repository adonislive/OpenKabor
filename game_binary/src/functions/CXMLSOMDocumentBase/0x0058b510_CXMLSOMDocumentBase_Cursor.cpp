#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x0058b510 CXMLSOMDocumentBase::Cursor (Mac, MMOBUGS CXMLSOMCursor& Cursor()): the cursor stack's last element, the current cursor
#include "CXMLSOMDocumentBase.h"
CXMLSOMCursor& CXMLSOMDocumentBase::Cursor()   // 0x0058b510
{
    int lastIndex = CursorStack.Count - 1;
    return CursorStack.Pages[lastIndex >> CursorStack.PageShift][CursorStack.PageMask & lastIndex];
}

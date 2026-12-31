// CXMLSOMCursorTraverseChildren::Cursor (0x0058e760) -- the document's cursor
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CXMLSOMCursorSave.h"
#include "CXMLSOMDocumentBase.h"

CXMLSOMCursor& CXMLSOMCursorTraverseChildren::Cursor()   // 0x0058e760
{
    return Document->Cursor();   // 0x0058b510
}

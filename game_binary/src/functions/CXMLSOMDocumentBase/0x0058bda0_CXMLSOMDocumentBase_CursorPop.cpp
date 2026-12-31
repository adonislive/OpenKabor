// 0x0058bda0 CXMLSOMDocumentBase::CursorPop (Mac, MMOBUGS bool CursorPop()): when the cursor stack holds more than the root's cursor,
// shrinks it by one (ArrayClass2<CXMLSOMCursor>::Assure 0x00592130) and returns 1; else 0
#include "CXMLSOMDocumentBase.h"
#pragma optimize("t", on)
bool CXMLSOMDocumentBase::CursorPop()   // 0x0058bda0
{
    int d = CursorStack.Count;
    if (d <= 1) return 0;
    int newD = d - 1;
    ArrayClass2<CXMLSOMCursor>* stack = &CursorStack;   // the cursor stack
    stack->Assure(newD); // 0x00592130
    if (stack->Pages != 0) {
        stack->Count = newD;
    }
    return 1;
}
#pragma optimize("", on)
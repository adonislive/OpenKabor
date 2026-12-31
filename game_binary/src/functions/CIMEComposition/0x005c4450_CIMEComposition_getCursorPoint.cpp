#include "CEditWnd.h"
#include "CXPoint.h"
// 0x005c4450 CIMEComposition::getCursorPoint() const (MMOBUGS EQClasses.h:2333; our earlier stand-in:
// IMEStub_gc::GetCaretCoordinates()): the edit window's caret point (CEditWnd::GetSelStartPt 0x005a3cc0), or (-1, -1) with no window
// Source shape: the result made (-1, -1) first, then assigned the window's point.
#include "CIMEComposition.h"



#pragma optimize("t", on)
CXPoint CIMEComposition::getCursorPoint() const   // 0x005c4450
{
    CXPoint result(-1, -1);
    if (EditWnd)
        result = EditWnd->GetSelStartPt();   // 0x005a3cc0
    return result;
}
#pragma optimize("", on)

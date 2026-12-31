// 0x00572660 CXWnd::DrawCursor (Mac DrawCursor(CXPoint, CXRect, bool&)): the parent window draws the cursor (slot 5) if there
// is one; without a parent, show is set false. 0 either way.

#pragma optimize("t", on)


#include "CXWnd.h"
#include "CXPoint.h"
// 0x00572660
int CXWnd::DrawCursor(CXPoint pt, CXRect rect, bool& show)   // CXWnd vtable 0x005eaa94 slot 5 (was the stand-in Owner_h::DoIt(int, int, CXRect_h, char*))
{
    if (ParentWnd != 0) {
        ParentWnd->DrawCursor(pt, rect, show);
        return 0;
    }
    show = false;
    return 0;
}

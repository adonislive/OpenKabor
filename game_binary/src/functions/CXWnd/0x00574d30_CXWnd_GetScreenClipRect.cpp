// 0x00574d30 CXWnd_GetScreenClipRect: the screen rect, clipped to the parent's client clip rect while ClipToParent
#pragma optimize("t", on)
#include "CXWnd.h"

CXRect CXWnd::GetScreenClipRect() const   // 0x00574d30
{
    CXRect rc = GetScreenRect();
    if (ClipToParent && ParentWnd)
        return CXRect(rc, ParentWnd->GetClientClipRect());   // the intersection, built in the returned rect
    return rc;
}
#pragma optimize("", on)

// 0x00574c10 CXWnd_GetClientClipRect: the client rect, clipped to the parent's client clip rect while ClipToParent
#pragma optimize("t", on)
#include "CXWnd.h"

CXRect CXWnd::GetClientClipRect() const   // 0x00574c10
{
    CXRect rc = GetClientRect();
    if (ClipToParent && ParentWnd)
        return CXRect(rc, ParentWnd->GetClientClipRect());   // the intersection, built in the returned rect
    return rc;
}
#pragma optimize("", on)

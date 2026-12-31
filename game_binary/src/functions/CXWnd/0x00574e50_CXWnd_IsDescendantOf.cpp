// 0x00574e50 CXWnd_IsDescendantOf
#include "CXWnd.h"
#pragma optimize("gty", on)
bool CXWnd::IsDescendantOf(const CXWnd* wnd) const   // 0x00574e50
{
    if (wnd == this) return false;
    const CXWnd* p = this;
    while (p) {
        if (p == wnd) return true;
        p = p->ParentWnd;
    }
    return false;
}
#pragma optimize("", on)

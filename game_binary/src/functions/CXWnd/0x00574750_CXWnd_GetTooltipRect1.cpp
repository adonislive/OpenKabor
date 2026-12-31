// 0x00574750 CXWnd::GetTooltipRect (MMOBUGS static GetTooltipRect(CXPoint, CXSize), its GetTooltipRect1): a
// rect of sz at pt -- to its right, or left of it when it would leave the screen; below it, or pinned above the screen bottom
#pragma optimize("t", on)
#include "CXSize.h"
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

CXRect CXWnd::GetTooltipRect(CXPoint pt, CXSize sz) {   // 0x00574750
    int x = pt.x;
    int y = pt.y;
    int w = sz.cx;
    int h = sz.cy;
    CXWndManager* s = *g_ppCXWndManager;   // 0x00809c34
    int sw = s->ScreenWidth;
    int sh = s->ScreenHeight;
    int left, top, right, bottom;
    if (w + x < sw) { left = x;     right = w + x; }
    else            { left = x - w; right = x;     }
    if (h + y < sh) { top = y;          bottom = h + y; }
    else            { top = sh - h - 1; bottom = sh - 1; }
    CXRect r;
    r.left = left;
    r.top = top;
    r.right = right;
    r.bottom = bottom;
    return r;
}

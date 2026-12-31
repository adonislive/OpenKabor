#include "CXWnd.h"
// 0x005741b0 CXWnd::DrawLasso (Mac, MMOBUGS static DrawLasso(CXRect, unsigned long, CXRect)): the rect's four
// one-pixel edges in color (DrawColoredRect 0x00574380), the clip held to the screen; 0, or -1 at the first that fails
// Source shape: the four calls in one && chain give the original's tail (success first, failure last)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer




#pragma optimize("t", on)

int CXWnd::DrawLasso(CXRect rect, unsigned long color, CXRect clip)   // 0x005741b0
{
    int t;
    if (rect.left > rect.right) {
        t = rect.left;
        rect.left = rect.right;
        rect.right = t;
    }
    if (rect.top > rect.bottom) {
        t = rect.top;
        rect.top = rect.bottom;
        rect.bottom = t;
    }

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ScreenWidth < clip.right) clip.right = mgr->ScreenWidth;
    if (mgr->ScreenHeight < clip.bottom) clip.bottom = mgr->ScreenHeight;

    if (DrawColoredRect(CXRect(rect.left, rect.top, rect.left + 1, rect.bottom), color, clip) >= 0 && // 0x00574380
        DrawColoredRect(CXRect(rect.left, rect.top, rect.right, rect.top + 1), color, clip) >= 0 && // 0x00574380
        DrawColoredRect(CXRect(rect.left, rect.bottom - 1, rect.right, rect.bottom), color, clip) >= 0 && // 0x00574380
        DrawColoredRect(CXRect(rect.right - 1, rect.top, rect.right, rect.bottom), color, clip) >= 0) // 0x00574380
        return 0;

    return -1;
}

#pragma optimize("", on)

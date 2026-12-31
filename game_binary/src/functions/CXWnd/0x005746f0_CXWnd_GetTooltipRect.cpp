// 0x005746f0 CXWnd::GetTooltipRect (MMOBUGS CXWnd__GetTooltipRect, Mac static GetTooltipRect(CXSize)): a rect of
// size at the mouse -- 16 to its right, or left of it when it would leave the screen; below it, or pinned above the screen bottom
#pragma optimize("t", on)
#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer
#include "CXRect.h"
#include "CXSize.h"
CXRect CXWnd::GetTooltipRect(CXSize size) {   // 0x005746f0
    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    int mouseX = mgr->AbsMouse.x;
    int sw = mgr->ScreenWidth;
    int sh = mgr->ScreenHeight;
    int cy = mgr->AbsMouse.y;
    int leftStore;
    int* lp = &leftStore;
    int right;
    if (mouseX + size.cx + 16 < sw) {
        leftStore = mouseX + 16;
        right = *lp + size.cx;      // Source shape: left read back through lp, the original's load order
    } else {
        leftStore = mouseX - size.cx;
        right = mouseX;
    }
    int bottom = size.cy + cy;
    if (bottom >= sh) {
        cy = sh - size.cy - 1;
        bottom = sh - 1;
    }
    CXRect result;
    result.left = leftStore;
    result.top = cy;
    result.right = right;
    result.bottom = bottom;
    return result;
}
#pragma optimize("", on)

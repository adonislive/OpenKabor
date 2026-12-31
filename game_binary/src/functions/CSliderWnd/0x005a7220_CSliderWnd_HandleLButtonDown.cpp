#include "CSliderWnd.h"
// 0x005a7220 CSliderWnd::HandleLButtonDown (Mac, MMOBUGS EQClasses.h:4072 HandleLButtonDown(CXPoint, unsigned int)): on the thumb
// (GetThumbRect 0x005a6f00), holds it and makes the slider the manager's active window; on the middle range
// (GetMiddleRangeRect 0x005a6d90) while not held, makes it active, moves the thumb there (SetThumbToOffset 0x005a6fb0) and holds it; 0

#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer





int CSliderWnd::HandleLButtonDown(int x, int y, unsigned int flags)
{
    CXRect rect;
    CXRect* r = &GetThumbRect();   // 0x005a6f00

    if (x >= r->left && x < r->right && y >= r->top && y < r->bottom) {
        Held = 1;
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd != this) {
            mgr->ActiveWndCount = 1;
            mgr->ActiveWnd = this;
            return 0;
        }
        mgr->ActiveWnd = this;
        mgr->ActiveWndCount = mgr->ActiveWndCount + 1;
        return 0;
    }

    CXRect* r2 = &GetMiddleRangeRect();   // 0x005a6d90
    if (x >= r2->left && x < r2->right && y >= r2->top && y < r2->bottom && Held == 0) {
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd != this) {
            mgr->ActiveWndCount = 1;
        } else {
            mgr->ActiveWndCount++;
        }
        mgr->ActiveWnd = this;

        CXRect* r3 = &GetMiddleRangeRect();   // 0x005a6d90
        SetThumbToOffset(x - r3->left); // 0x005a6fb0
        Held = 1;
        Clicked = 1;
    }
    return 0;
}
#pragma optimize("", on)

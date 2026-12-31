// 0x005a7310 CSliderWnd::HandleLButtonUp (Mac, MMOBUGS EQClasses.h:4073 HandleLButtonUp(CXPoint, unsigned int)): lets the thumb go (the mouse-over flag
// off when the mouse is off the thumb, GetThumbRect 0x005a6f00) and lowers the manager's active count; 0
#pragma optimize("t", on)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer





#include "CSliderWnd.h"
int CSliderWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // 0x005a7310
{
    CXRect rect;
    CXRect* r = &GetThumbRect();   // 0x005a6f00

    if (x < r->left || x >= r->right || y < r->top || y >= r->bottom) {
        Clicked = 0;
    }
    Held = 0;

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd == this) {
        int cnt = --mgr->ActiveWndCount;
        if (cnt <= 0) {
            mgr->ActiveWnd = 0;
        }
    }
    return 0;
}
#pragma optimize("", on)

#include "CButtonWnd.h"
// 0x00595330 CButtonWnd::HandleLButtonDown: marks the left button down, checks the button and takes the window manager's capture;
// pressed inside it with the flag 0x10 while enabled, notifies the parent (4); returns 0, or -1 when the parent refuses.
// The tests jump into the notification test's then-branch (ret0), so return 0 comes before return -1, as in eqgame.

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"




#pragma optimize("t", on)
int CButtonWnd::HandleLButtonDown(int x, int y, unsigned int eventInfo)   // 0x00595330
{
    CXRect r = GetScreenRect(); // 0x005751c0
    unsigned int hi = eventInfo >> 16;
    MouseButtonState |= 1;
    SetCheck(1); // 0x00595790

    CXWndManager* pMgr = *g_ppCXWndManager;   // 0x00809c34
    if (pMgr->ActiveWnd != this) {
        pMgr->ActiveWndCount = 1;
    } else {
        pMgr->ActiveWndCount = pMgr->ActiveWndCount + 1;
    }
    pMgr->ActiveWnd = this;

    if (x < r.left) goto ret0;
    if (x >= r.right) goto ret0;
    if (y < r.top) goto ret0;
    if (y >= r.bottom) goto ret0;
    if (hi == 1) goto ret0;
    if (!ParentWnd) goto ret0;
    if (!(eventInfo & 0x10)) goto ret0;
    if (!IsEnabled) goto ret0;
    if (ParentWnd->WndNotification(this, 4, 0) >= 0) {
ret0:
        return 0;
    }
    return -1;
}
#pragma optimize("", on)

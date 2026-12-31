#include "CButtonWnd.h"
// 0x00595500 CButtonWnd::HandleRButtonDown: the right-button form of HandleLButtonDown 0x00595330 (notification 5)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer




#pragma optimize("t", on)
int CButtonWnd::HandleRButtonDown(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x00595500
{
    int result = -1;
    CXRect rect = GetScreenRect(); // 0x005751c0
    unsigned int flagsHi = mouseFlags >> 0x10;
    MouseButtonState |= 2;
    SetCheck(1); // 0x00595790
    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd != this)
        mgr->ActiveWndCount = 1;
    else
        mgr->ActiveWndCount += 1;
    mgr->ActiveWnd = this;
    if (mouseX >= rect.left && mouseX < rect.right &&
        mouseY >= rect.top && mouseY < rect.bottom &&
        flagsHi != 1 &&
        ParentWnd != 0 &&
        (mouseFlags & 0x10) != 0 &&
        IsEnabled != 0)
    {
        CXWnd* p = ParentWnd;
        if (p->WndNotification(this, 5, 0) < 0)
            goto done;
    }
    result = 0;
done:
    return result;
}
#pragma optimize("", on)

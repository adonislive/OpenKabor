#include "CButtonWnd.h"
// 0x005955c0 CButtonWnd::HandleRButtonUp: the right-button form of HandleLButtonUpAfterHeld 0x00595450 (notification 3)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer




#pragma optimize("t", on)
int CButtonWnd::HandleRButtonUp(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x005955c0
{
    if (MouseButtonState & 2) {
        CXRect rect = GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&mouseFlags) >> 0x10;
        SetCheck(0); // 0x00595790
        if (mouseX >= rect.left && mouseX < rect.right &&
            mouseY >= rect.top && mouseY < rect.bottom &&
            flagsHi != 1 &&
            ParentWnd != 0 &&
            IsEnabled != 0)
        {
            CXWnd* p = ParentWnd;
            p->WndNotification(this, 0x03, 0);
        }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
        MouseButtonState &= ~2;
    }
    return 0;
}
#pragma optimize("", on)

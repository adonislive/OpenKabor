#include "CButtonWnd.h"
// 0x00595450 CButtonWnd::HandleLButtonUpAfterHeld: while the left button is down on it, unchecks the button, notifies the parent
// (0x18) when released inside it while enabled, ends the window manager's capture of it and clears the left-button bit

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer




#pragma optimize("t", on)
int CButtonWnd::HandleLButtonUpAfterHeld(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x00595450
{
    if (MouseButtonState & 1) {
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
            p->WndNotification(this, 0x18, 0);
        }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
        MouseButtonState &= ~1;
    }
    return 0;
}
#pragma optimize("", on)

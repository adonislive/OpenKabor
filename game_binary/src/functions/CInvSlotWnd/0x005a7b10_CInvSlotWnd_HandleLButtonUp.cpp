#include "CInvSlotWnd.h"
// 0x005a7b10 CInvSlotWnd::HandleLButtonUp (Zeal game_ui.h:605, Mac, MMOBUGS EQClasses.h:2501 HandleLButtonUp(CXPoint, unsigned int)): while it is
// active, a release on the slot (not hit type 1) goes to its CInvSlot (CInvSlot::HandleLButtonUp 0x00421e48, with the hot-button flag)
// and notifies the parent (WndNotification 0x00575470, 1); then lowers the manager's active count and stops being active; 0

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"


#include "CInvSlot.h"




#pragma optimize("t", on)
int CInvSlotWnd::HandleLButtonUp(int x, int y, unsigned int flags)   // 0x005a7b10
{
    if (Active == 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 16;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1)
        {
            if (InvSlot != 0) {
                (InvSlot->*(void (CInvSlot::*)(char, char, char))&CInvSlot::HandleLButtonUp)((char)x, (char)y, HotButtonSlot);   // 0x00421e48 (definer takes CXPoint, char)
            }
            if (ParentWnd != 0) {
                ParentWnd->WndNotification(this, 1, 0);
            }
        }
        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        int n = --mgr->ActiveWndCount;
        if (n <= 0) {
            mgr->ActiveWnd = 0;
        }
        Active = 0;
    }
    return 0;
}
#pragma optimize("", on)

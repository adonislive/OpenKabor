#include "CInvSlotWnd.h"
// 0x005a7d10 CInvSlotWnd::HandleLButtonUpAfterHeld (Mac, MMOBUGS EQClasses.h:2502): as HandleLButtonUp 0x005a7b10, after a hold: its CInvSlot's
// (CInvSlot::HandleLButtonUpAfterHeld 0x004d0c0e, empty in this build) unless it is a hot-button slot, and message 0x18

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"


#include "CInvSlot.h"   // the slot




#pragma optimize("t", on)
int CInvSlotWnd::HandleLButtonUpAfterHeld(int x, int y, unsigned int flags)   // 0x005a7d10
{
    if (Active == 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 16;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1)
        {
            if (InvSlot != 0 && HotButtonSlot == 0) {
                InvSlot->HandleLButtonUpAfterHeld(CXPoint(x, y));   // 0x004d0c0e (empty)
            }
            if (ParentWnd != 0) {
                ParentWnd->WndNotification(this, 0x18, 0);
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

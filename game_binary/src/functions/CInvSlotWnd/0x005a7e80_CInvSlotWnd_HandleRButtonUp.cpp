#include "CInvSlotWnd.h"
#include "CInvSlot.h"
// 0x005a7e80 CInvSlotWnd::HandleRButtonUp (Zeal game_ui.h:610, Mac, MMOBUGS EQClasses.h:2505): as HandleLButtonUp 0x005a7b10 with the right button
// (CInvSlot::HandleRButtonUp 0x00422804; message 3)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"






#pragma optimize("t", on)
int CInvSlotWnd::HandleRButtonUp(int x, int y, unsigned int flags)   // 0x005a7e80
{
    if (Active == 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 16;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1)
        {
            if (InvSlot != 0) {
                InvSlot->HandleRButtonUp(x, y); // 0x00422804
            }
            if (ParentWnd != 0) {
                ParentWnd->WndNotification(this, 3, 0);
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

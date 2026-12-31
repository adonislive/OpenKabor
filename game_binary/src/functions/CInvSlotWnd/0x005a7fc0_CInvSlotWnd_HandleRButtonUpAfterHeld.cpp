#include "CInvSlotWnd.h"
#include "CInvSlot.h"
#include "CItemDisplayWnd.h"
// 0x005a7fc0 CInvSlotWnd::HandleRButtonUpAfterHeld (Mac, MMOBUGS EQClasses.h:2506): as HandleLButtonUpAfterHeld 0x005a7d10 with the right button, for
// hot-button slots too (CInvSlot::HandleRButtonUpAfterHeld 0x004229cf; message 0x19)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"






#pragma optimize("t", on)
int CInvSlotWnd::HandleRButtonUpAfterHeld(int x, int y, unsigned int flags)   // 0x005a7fc0
{
    if (Active == 1) {
        CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
        unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 16;
        if (x >= rect.left && x < rect.right &&
            y >= rect.top && y < rect.bottom &&
            flagsHi != 1)
        {
            if (InvSlot != 0) {
                InvSlot->HandleRButtonUpAfterHeld(x, y); // 0x004229cf
            }
            if (ParentWnd != 0) {
                ParentWnd->WndNotification(this, 0x19, 0);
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

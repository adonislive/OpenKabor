#include "CInvSlotWnd.h"
// 0x005a7dc0 CInvSlotWnd::HandleRButtonDown (Mac, MMOBUGS EQClasses.h:2503): as HandleLButtonDown 0x005a7bc0 with the right button (its CInvSlot's,
// CInvSlot::HandleRButtonDown 0x004d0c0e, empty in this build; message 5)

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"


#include "CInvSlot.h"   // the slot




#pragma optimize("t", on)
int CInvSlotWnd::HandleRButtonDown(int x, int y, unsigned int flags)   // 0x005a7dc0
{
    if (Active == 1)
        return 0;

    int ret = -1;
    CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
    Active = 1;

    CXWndManager** pmgr = g_ppCXWndManager;   // 0x00809c34
    unsigned int flagsHi = flags >> 16;
    CXWndManager* mgr = *pmgr;
    if (mgr->ActiveWnd != this)
        mgr->ActiveWndCount = 1;
    else
        mgr->ActiveWndCount++;
    mgr->ActiveWnd = this;

    if (x >= rect.left && x < rect.right &&
        y >= rect.top && y < rect.bottom &&
        flagsHi != 1)
    {
        if (InvSlot != 0)
            InvSlot->HandleRButtonDown(CXPoint(x, y));   // 0x004d0c0e (empty)
        if (ParentWnd != 0 && (flags & 0x10) != 0) {
            if (ParentWnd->WndNotification(this, 5, 0) < 0)
                goto out;
        }
    }
    ret = 0;
out:
    return ret;
}
#pragma optimize("", on)

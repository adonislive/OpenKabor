// 0x005a7bc0 CInvSlotWnd::HandleLButtonDown (Mac, MMOBUGS EQClasses.h:2499 HandleLButtonDown(CXPoint, unsigned int)): unless already active, becomes
// active and the manager's active window; a press on the slot (not hit type 1) goes to its CInvSlot
// (CInvSlot::HandleLButtonDown 0x004d0c0e, empty in this build) and, with flag 0x10, notifies the parent (WndNotification 0x00575470, 4); -1 when that fails, else 0

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


#include "CInvSlot.h"   // the slot object at +0x118 (SetInvSlot 0x005a7780 stores it, the dtor clears its window)



#pragma optimize("t", on)
#include "CInvSlotWnd.h"
int CInvSlotWnd::HandleLButtonDown(int mouseX, int mouseY, unsigned int mouseFlags)   // 0x005a7bc0
{
    if (Active == 1)
        return 0;

    int result = -1;


    CXRect rect = GetScreenRect(); // 0x005751c0
    unsigned int flagsHi = mouseFlags >> 0x10;
    Active = 1;

    CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
    if (mgr->ActiveWnd != this)
        mgr->ActiveWndCount = 1;
    else
        mgr->ActiveWndCount += 1;
    mgr->ActiveWnd = this;

    if (mouseX >= rect.left && mouseX < rect.right &&
        mouseY >= rect.top && mouseY < rect.bottom &&
        flagsHi != 1)
    {
        CInvSlot* slot = InvSlot;
        if (slot != 0)
            slot->HandleLButtonDown(CXPoint(mouseX, mouseY));   // 0x004d0c0e (empty in this build; declared with no body, the link takes EQ_PC::CheckSkillImprove's copy: dedefine.txt)

        CXWnd* p = ParentWnd;
        if (p != 0 && (mouseFlags & 0x10) != 0) {
            if (p->WndNotification(this, 4, 0) < 0)
                goto done;
        }
    }
    result = 0;
done:
    return result;
}
#pragma optimize("", on)

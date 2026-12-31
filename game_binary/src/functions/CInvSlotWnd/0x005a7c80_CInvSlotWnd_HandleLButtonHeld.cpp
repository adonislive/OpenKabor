#include "CInvSlotWnd.h"
#include "CInvSlot.h"
// 0x005a7c80 CInvSlotWnd::HandleLButtonHeld (Mac, MMOBUGS EQClasses.h:2500): while active, a hold on the slot goes to its CInvSlot unless it is a
// hot-button slot (CInvSlot::HandleLButtonHeld 0x00422353) and notifies the parent (WndNotification 0x00575470, 0x16); 0

#include "CXWnd.h"





#pragma optimize("t", on)
int CInvSlotWnd::HandleLButtonHeld(int x, int y, unsigned int flags)   // 0x005a7c80
{
    if (Active != 1)
        return 0;

    CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
    unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 16;
    if (x >= rect.left && x < rect.right &&
        y >= rect.top && y < rect.bottom &&
        flagsHi != 1)
    {
        if (InvSlot != 0 && HotButtonSlot == 0) {
            InvSlot->HandleLButtonHeld(x, y); // 0x00422353
        }
        if (ParentWnd != 0) {
            ParentWnd->WndNotification(this, 0x16, 0);
        }
    }
    return 0;
}
#pragma optimize("", on)

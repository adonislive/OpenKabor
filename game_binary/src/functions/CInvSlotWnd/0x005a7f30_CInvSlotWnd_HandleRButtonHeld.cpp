#include "CInvSlotWnd.h"
#include "CInvSlot.h"
// 0x005a7f30 CInvSlotWnd::HandleRButtonHeld (Mac, MMOBUGS EQClasses.h:2504): as HandleLButtonHeld 0x005a7c80 with the right button, for hot-button
// slots too (CInvSlot::HandleRButtonHeld 0x00422987; message 0x17)

#include "CXWnd.h"





#pragma optimize("t", on)
int CInvSlotWnd::HandleRButtonHeld(int x, int y, unsigned int flags)   // 0x005a7f30
{
    if (Active != 1)
        return 0;

    CXRect rect = ((CXWnd*)(this))->GetScreenRect(); // 0x005751c0
    unsigned int flagsHi = (*(volatile unsigned int*)&flags) >> 16;
    if (x >= rect.left && x < rect.right &&
        y >= rect.top && y < rect.bottom &&
        flagsHi != 1)
    {
        if (InvSlot != 0) {
            InvSlot->HandleRButtonHeld(x, y); // 0x00422987
        }
        if (ParentWnd != 0) {
            ParentWnd->WndNotification(this, 0x17, 0);
        }
    }
    return 0;
}
#pragma optimize("", on)

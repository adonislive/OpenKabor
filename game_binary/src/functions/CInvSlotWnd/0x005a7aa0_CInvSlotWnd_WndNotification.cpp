#include "CInvSlotWnd.h"
#include "CInvSlot.h"
// 0x005a7aa0 CInvSlotWnd::WndNotification (Mac, MMOBUGS EQClasses.h:2507): on message 0x1D passes the quantity its data points to to its CInvSlot
// (CInvSlot::SliderComplete 0x00421d1e); 0

#pragma optimize("t", on)



int CInvSlotWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x005a7aa0
{
    if (msg == 0x1d) {
        if (InvSlot) {
            InvSlot->SliderComplete(*((int*)data)); // 0x00421d1e
        }
    }
    return 0;
}
#pragma optimize("", on)

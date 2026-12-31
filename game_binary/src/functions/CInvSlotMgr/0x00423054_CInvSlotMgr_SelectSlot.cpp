extern int g_0x006304fc; // best guess: pinstSelectedItem

// 0x00423054 CInvSlotMgr_SelectSlot
// stdcall, 1 param

#include "CInvSlotMgr.h"
#include "CInvSlot.h"
#include "CInvSlotWnd.h"
void CInvSlotMgr::SelectSlot(void* newSlot)   // 0x00423054
{
    CInvSlot* oldSlot = (CInvSlot*)g_0x006304fc;
    if (oldSlot) {
        CInvSlotWnd* wnd = oldSlot->InvSlotWnd;
        if (wnd) {
            wnd->Selected = 0;
        }
    }
    g_0x006304fc = (int)newSlot;
    if ((CInvSlot*)newSlot) {
        CInvSlotWnd* wnd = ((CInvSlot*)newSlot)->InvSlotWnd;
        if (wnd) {
            wnd->Selected = 1;
        }
    }
}

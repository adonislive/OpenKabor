#include "CInvSlotWnd.h"

// 0x005a7780 CInvSlotWnd::SetInvSlot (Mac, MMOBUGS EQClasses.h:2495 SetInvSlot(CInvSlot*)): sets its CInvSlot
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CInvSlotWnd::SetInvSlot(CInvSlot* slot)   // 0x005a7780
{
    InvSlot = slot;
}

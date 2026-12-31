#include "CItemDisplayWnd.h"
#include "CInvSlot.h"

// 0x004229cf CInvSlot_HandleRButtonUpAfterHeld
// Mac (__ZN8CInvSlot24HandleRButtonUpAfterHeldE7CXPoint), PPC (HandleRButtonUpAfterHeld__8CInvSlotF7CXPoint) and
// MMOBUGS's list (EQClasses.h:2455); ours: CheckItemDisplayWindowAndActivat. When the held right button comes up it
// closes the item display window. Caller: CInvSlotWnd::HandleRButtonUpAfterHeld 0x005a7fc0. Moved from CItemDisplayWnd/.
// 0x004229cf
void CInvSlot::HandleRButtonUpAfterHeld(int a, int b)   // 0x004229cf (a CInvSlot member: CInvSlotWnd::HandleRButtonUpAfterHeld 0x005a7fc0 calls it on its slot)
{
    CItemDisplayWnd* wnd = g_pItemDisplayWnd;
    if (wnd->IsActivated) { wnd->Deactivate(); }
}

// trailing data from 0x004229cf block

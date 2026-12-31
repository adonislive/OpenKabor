#include "CItemDisplayWnd.h"
#include "EQ_Item.h"

// 0x00422987 CInvSlot_HandleRButtonHeld
// Mac (__ZN8CInvSlot17HandleRButtonHeldE7CXPoint), PPC (HandleRButtonHeld__8CInvSlotF7CXPoint), MMOBUGS's list
// (EQClasses.h:2453) and Zeal (item_display.cpp:967, a note at 0x4229BE inside it); ours: DisplayItemIfValid. On a held
// right button it shows the slot's item in the item display window (not for slots 8000-8030).
// Caller: CInvSlotWnd::HandleRButtonHeld 0x005a7f30.
// thiscall, 2 stack params (but only 1 used?), RET 8


#include "CInvSlot.h"
#include "CInvSlotWnd.h"
void CInvSlot::HandleRButtonHeld(int, int)   // 0x00422987
{
    EQ_Item* item = Item;
    if (!item)
        return;
    CInvSlotWnd* wnd = InvSlotWnd;
    if (!wnd)
        return;
    int slot = wnd->EQType;
    if (slot == -1)
        return;
    if (slot >= 8000 && slot <= 8030)
        return;
    CItemDisplayWnd* dispWnd = g_pItemDisplayWnd;
    dispWnd->SetItem(item, 1);
    g_pItemDisplayWnd->Activate();
}

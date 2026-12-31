#include "CContainerWnd.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"
#include "EQ_Item.h"

// 0x004176b9 CContainerWnd_ContainsNoDrop
// MMOBUGS's list's name only (EQClasses.h:1355, bool ContainsNoDrop(void)); ours: CheckCloseable2. True when one of
// the 10 slots holds an item whose NoDrop is 0. Caller: CheckCloseable 0x0041766e.
bool CContainerWnd::ContainsNoDrop()   // 0x004176b9
{
    for (int i = 0; i < 10; i++) {
        CInvSlotWnd* elem = ContainerSlot[i];
        if (elem == 0) continue;
        CInvSlot* sub = elem->InvSlot;
        EQ_Item* sub2 = sub->Item;
        if (sub2 == 0) continue;
        if (sub2->NoDrop == 0) return true;
    }
    return false;
}

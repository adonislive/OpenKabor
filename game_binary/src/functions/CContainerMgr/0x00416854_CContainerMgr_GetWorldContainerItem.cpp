#include "EQ_Container.h"
#include "EQ_Item.h"

// 0x00416854 CContainerMgr_GetWorldContainerItem
// Mac (__ZN13CContainerMgr21GetWorldContainerItemEi), PPC (GetWorldContainerItem__13CContainerMgrFi) and MMOBUGS's list
// (EQClasses.h:1323); ours: GetContainerItemByIndex. The item in slot n of the open world container, or 0.
// Caller: CInvSlotMgr::UpdateSlots 0x00423089.
// thiscall, 1 stack param



#include "CContainerMgr.h"
EQ_Item* CContainerMgr::GetWorldContainerItem(int index)   // 0x00416854 (EQ_Item*: MMOBUGS's list; ours was int)
{
    if (!WorldContainer) return 0;
    if (index < 0) return 0;
    int count = (int)WorldContainer->Capacity;
    if (index < count) {
        return WorldContainer->items[index];
    }
    return 0;
}

#include "EQ_Container.h"
// 0x0041682c CContainerMgr_SetWorldContainerItem
// Mac (__ZN13CContainerMgr21SetWorldContainerItemEP7EQ_Itemi), PPC (SetWorldContainerItem__13CContainerMgrFP7EQ_Itemi)
// and MMOBUGS's list (EQClasses.h:1330); ours: SetContainerItem. It stores an item in slot n of the open world
// container (WorldContainer), if n is in range. Caller: msg_snd_weq_wnotes 0x004e355d.
#include "CContainerMgr.h"
void CContainerMgr::SetWorldContainerItem(EQ_Item* item, int slotIndex)   // 0x0041682c (EQ_Item*: Mac, PPC and MMOBUGS's list; ours was int)
{
    if (WorldContainer && slotIndex >= 0 && slotIndex < WorldContainer->Capacity)
        WorldContainer->items[slotIndex] = item;
}

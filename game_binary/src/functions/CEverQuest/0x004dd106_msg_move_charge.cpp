#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_PC.h"


struct BagSub { int bag; int sub; };

static __inline BagSub unpackSlot(int packed)
{
    BagSub bs;
    bs.bag = packed / 10;
    bs.sub = packed % 10;
    return bs;
}

// 0x004dd106 msg_move_charge
// PPC names it, msg_move_charge(int, int, int), the same signature; it sits with msg_launchspell_info 0x004dd19d and
// msg_move_item 0x004dd564, both (int, int, int), as here. Ours was RemoveItemQuantity (file decreaseSkillPoints, no label
// line). Message 0x4147 (DeleteCharge), record moveItem.
extern "C" int __cdecl msg_move_charge(int slotId, int destSlot, int amount)   // 0x004dd106
{
    if (destSlot != -1) return 0;
    if (amount > -1) return 0;

    EQ_Item** slot;
    if (slotId < 30) {
        if (g_pCharInfo->Inventory[slotId] != 0)
            slot = &g_pCharInfo->Inventory[slotId];
        else
            return 0;
    } else {
        BagSub bs = unpackSlot(slotId - 30);
        EQ_Item* container = g_pCharInfo->Inventory[bs.bag];
        if (container == 0) return 0;
        if (container->Type != 1) return 0;
        if (((EQ_Container*)container)->items[bs.sub] != 0)
            slot = &((EQ_Container*)container)->items[bs.sub];
        else
            return 0;
    }

    unsigned char absAmt = (unsigned char)(-amount);
    EQ_Equipment* item = (EQ_Equipment*)*slot;
    if (absAmt >= item->StackCount) {
        ::operator delete((void*)item);  // 0x005c63b3
        item = 0;
    } else {
        item->StackCount -= absAmt;
    }
    *slot = (EQ_Item*)item;
    return 1;
}

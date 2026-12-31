#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x005287e7 CEverQuest_UseCharge
// A __stdcall free function (RET 4) standing for Mac's and PPC's member CEverQuest::UseCharge(unsigned long), this function 0x005287e7.
// Typed global pointers (ci->EBX, g_pEQMain->ECX). Second type test re-reads the slot so
// c2 keeps the 0xb2 byte uncached and the null re-test alive (twin 0x004b917d).
// Each match gotos its OWN full body at the end -- c2 cross-jumps them itself
// (r1d+r4d -> ad3, container bodies -> ac0/af6, decrements -> b0f). No hand-merging.

#include "EQ_PC.h"


#include "EQ_Main.h"


#define ci g_pCharInfo

void __stdcall CEverQuest_UseCharge(unsigned long itemId)   // 0x005287e7
{
    EQ_Item* itemData;
    EQ_Item* sub;
    EQ_Item* sub4;
    EQ_Item** itemPtrLocation;
    char chargesRemaining;
    int slotIndex;
    int itemOffset;
    int containerItemIndex;
    EQ_Item** skillSlotPtr;

    if (ci == 0)
        return;
    if (g_pEQMain != 0)
        g_pEQMain->NeedsRedraw = 1;

    // region 1: inventory[1..29]
    slotIndex = 1;
    skillSlotPtr = &ci->Inventory[1];
    while (slotIndex <= 29) {
        itemData = *skillSlotPtr;
        if (itemData != 0 && itemData->Type == 0 && (unsigned long)itemData->InstanceId == itemId)
            goto lab_r1d;
        if (*skillSlotPtr != 0 && (char)(*skillSlotPtr)->Type == 1) {
            for (itemOffset = 0; itemOffset < (int)((EQ_Container*)itemData)->Capacity; itemOffset++) {
                sub = ((EQ_Container*)itemData)->items[itemOffset];
                if (sub != 0 && sub->Type == 0 && (unsigned long)sub->InstanceId == itemId)
                    goto lab_r1c;
            }
        }
        slotIndex++;
        skillSlotPtr++;
    }

    // region 2: inventory[0]  (direct body is inline in the original)
    itemData = ci->Inventory[0];
    if (itemData != 0 && itemData->Type == 0 && (unsigned long)itemData->InstanceId == itemId) {
        chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
        if (chargesRemaining == 1) {
            ::operator delete(itemData);  // 0x005c63b3
            ci->Inventory[0] = 0;
            return;
        }
        ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
        return;
    }
    goto lab_r2cont;

lab_r1d:
    itemData = ci->Inventory[slotIndex];
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        ci->Inventory[slotIndex] = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
    return;

lab_r2cont:
    if (ci->Inventory[0] != 0 && (char)(ci->Inventory[0])->Type == 1) {
        for (itemOffset = 0; itemOffset < (int)((EQ_Container*)itemData)->Capacity; itemOffset++) {
            sub = ((EQ_Container*)itemData)->items[itemOffset];
            if (sub != 0 && sub->Type == 0 && (unsigned long)sub->InstanceId == itemId)
                goto lab_r2c;
        }
    }

    // region 3: EQ_Main TradeMyItems[0..7] (while TradeOpen)
    if (g_pEQMain == 0)
        return;
    if (g_pEQMain->TradeOpen != 0) {
        slotIndex = 0;
        while (slotIndex < 8) {
            itemData = g_pEQMain->TradeMyItems[slotIndex];
            if (itemData != 0 && itemData->Type == 0 && (unsigned long)itemData->InstanceId == itemId)
                goto lab_r3d;
            if (g_pEQMain->TradeMyItems[slotIndex] != 0 && (char)g_pEQMain->TradeMyItems[slotIndex]->Type == 1) {
                for (itemOffset = 0; itemOffset < (int)((EQ_Container*)itemData)->Capacity; itemOffset++) {
                    sub = ((EQ_Container*)itemData)->items[itemOffset];
                    if (sub != 0 && sub->Type == 0 && (unsigned long)sub->InstanceId == itemId)
                        goto lab_r3c;
                }
            }
            slotIndex++;
        }
    }

    // region 4: CharInfo InventoryBankItem[0..7] (while BankOpen)
    if (g_pEQMain->BankOpen == 0)
        return;
    slotIndex = 0;
    skillSlotPtr = ci->InventoryBankItem;
    while (slotIndex < 8) {
        itemData = *skillSlotPtr;
        if (itemData != 0 && itemData->Type == 0 && (unsigned long)itemData->InstanceId == itemId)
            goto lab_r4d;
        if (*skillSlotPtr != 0 && (char)(*skillSlotPtr)->Type == 1) {
            for (containerItemIndex = 0; containerItemIndex < (int)((EQ_Container*)itemData)->Capacity; containerItemIndex++) {
                sub4 = ((EQ_Container*)itemData)->items[containerItemIndex];
                if (sub4 != 0 && sub4->Type == 0 && (unsigned long)sub4->InstanceId == itemId)
                    goto lab_r4c;
            }
        }
        slotIndex++;
        skillSlotPtr++;
    }
    return;

lab_r3d:
    itemData = g_pEQMain->TradeMyItems[slotIndex];
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        g_pEQMain->TradeMyItems[slotIndex] = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
    return;

lab_r1c:
    itemPtrLocation = &((EQ_Container*)itemData)->items[itemOffset];
    itemData = *itemPtrLocation;
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        *itemPtrLocation = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
    return;

lab_r2c:
    itemPtrLocation = &((EQ_Container*)itemData)->items[itemOffset];
    itemData = *itemPtrLocation;
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        *itemPtrLocation = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
    return;

lab_r3c:
    itemPtrLocation = &((EQ_Container*)itemData)->items[itemOffset];
    itemData = *itemPtrLocation;
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        *itemPtrLocation = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
    return;

lab_r4d:
    itemData = ci->InventoryBankItem[slotIndex];
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        ci->InventoryBankItem[slotIndex] = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
    return;

lab_r4c:
    itemPtrLocation = &((EQ_Container*)itemData)->items[containerItemIndex];
    itemData = *itemPtrLocation;
    chargesRemaining = (char)((EQ_Equipment*)itemData)->StackCount;
    if (chargesRemaining == 1) {
        ::operator delete(itemData);  // 0x005c63b3
        *itemPtrLocation = 0;
        return;
    }
    ((EQ_Equipment*)itemData)->StackCount = chargesRemaining - 1;
}

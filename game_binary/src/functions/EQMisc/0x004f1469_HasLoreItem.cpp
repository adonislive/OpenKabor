#include "EQ_Container.h"
#include "EQ_Item.h"
// loop1's latch order: bagSlot++, idPtr++, inventoryItemPtr++ (short walker
// before int walker, matching loop2's attested order).
#include "EQMisc.h"
#include "EQ_PC.h"
// 0x004f1469
int HasLoreItem(EQ_PC* CharInfo_, short itemId, EQ_Item* itemPtr_)   // 0x004f1469 (was g_0x004f1469 taking int, short, int -- Mac / PPC: HasLoreItem(EQ_PC*, short, EQ_Item*))
{
    EQ_PC* CharInfo = CharInfo_;
    int bagSlot;
    EQ_Item* itemData; short* inventoryIdPtr; EQ_Item** containerItemPtr; EQ_Item** inventoryItemPtr;
    EQ_Item** slot; int bagSlotIndex; short* idPtr; short* containerIdPtr; short* containerBase;
    int slotIndex;
    if ((itemPtr_ != 0) && (itemPtr_->LoreName[0] == '*')) {
        slotIndex = 0;
        while (1) {
            if (CharInfo->InventoryItemId[slotIndex] == itemId) { return 1; }
            {
                int item = (int)CharInfo->Inventory[slotIndex];
                if (item != 0) {
                    if (((EQ_Item*)item)->ID == itemId) { return 1; }
                    if (((EQ_Item*)item)->Type == 1) {
                        if (slotIndex == 0) { bagSlotIndex = 8; }
                        else { bagSlotIndex = slotIndex - 0x16; }
                        {
                            int numSlots;
                            bagSlot = 0;
                            numSlots = ((EQ_Container*)item)->Capacity;
                            if (numSlots > 0) {
                                inventoryItemPtr = ((EQ_Container*)item)->items;
                                idPtr = &CharInfo->BagItemId[bagSlotIndex * 10];
                                do {
                                    if (*idPtr == itemId) { return 1; }
                                    itemData = *inventoryItemPtr;
                                    if ((itemData != 0) && (itemData->ID == itemId)) { return 1; }
                                    bagSlot = bagSlot + 1;
                                    idPtr = idPtr + 1;
                                    inventoryItemPtr = inventoryItemPtr + 1;
                                } while (bagSlot < numSlots);
                            }
                        }
                    }
                }
            }
            slotIndex = slotIndex + 1;
            if (slotIndex >= 0x1e) break;
        }
        slotIndex = 0;
        containerBase = CharInfo->BankBagItemId;
        slot = (CharInfo)->InventoryBankItem;
        inventoryIdPtr = CharInfo->BankItemId;
        while (slotIndex < 8) {
            if (*inventoryIdPtr == itemId) { return 1; }
            {
                int item = (int)*slot;
                if (item != 0) {
                    if (((EQ_Item*)item)->ID == itemId) { return 1; }
                    if (((EQ_Item*)item)->Type == 1) {
                        {
                            int numSlots;
                            bagSlot = 0;
                            numSlots = ((EQ_Container*)item)->Capacity;
                            if (numSlots > 0) {
                                containerIdPtr = containerBase;
                                containerItemPtr = ((EQ_Container*)item)->items;
                                do {
                                    if (*containerIdPtr == itemId) { return 1; }
                                    itemData = *containerItemPtr;
                                    if ((itemData != 0) && (itemData->ID == itemId)) { return 1; }
                                    bagSlot = bagSlot + 1;
                                    containerIdPtr = containerIdPtr + 1;
                                    containerItemPtr = containerItemPtr + 1;
                                } while (bagSlot < numSlots);
                            }
                        }
                    }
                }
            }
            slotIndex = slotIndex + 1;
            containerBase = containerBase + 10;
            inventoryIdPtr = inventoryIdPtr + 1;
            slot = slot + 1;
        }
    }
    return 0;
}

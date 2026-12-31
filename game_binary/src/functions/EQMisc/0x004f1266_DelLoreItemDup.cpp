#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_PC.h"

int __cdecl DelLoreItemDup(EQ_PC* charInfo, int sourceSlotIndex, int containerSlotIndex, short loreItemId, EQ_Item* item)   // 0x004f1266
{
    EQ_Item** invSlot;
    EQ_Item** currentSlotPtr;
    EQ_Item** bagSlot;
    EQ_Item** containerItemPtr;
    int currentSlotIndex;
    int slot;
    void *slotItem;

    if (item->LoreName[0] != '*') {
        return 0;
    }
    currentSlotIndex = 0;
    invSlot = charInfo->Inventory;
    do {
        EQ_Container* container = (EQ_Container*)*invSlot;
        if (container != 0) {
            if (((char)container->Type == '\x01') && (slot = 0, 0 < container->Capacity)) {
                bagSlot = &container->items[0];
                do {
                    if (((currentSlotIndex != sourceSlotIndex) || (slot != containerSlotIndex)) &&
                        (slotItem = (void*)*bagSlot, slotItem != 0) &&
                        (((EQ_Item*)slotItem)->ID == loreItemId)) {
                        ::operator delete(slotItem);  // 0x005c63b3
                        *bagSlot = 0;
                    }
                    slot = slot + 1;
                    bagSlot = bagSlot + 1;
                } while (slot < (int)(unsigned int)container->Capacity);
            }
            slotItem = (void*)*invSlot;
            if ((((EQ_Item*)slotItem)->ID == loreItemId) && (currentSlotIndex != sourceSlotIndex)) {
                if (((EQ_Item*)slotItem)->Type == 1) {
                    if (slotItem != 0) {
                        ((EQ_Container*)slotItem)->~EQ_Container();   // ~EQ_Container 0x004cd789
                        goto LAB1;
                    }
                }
                else {
LAB1:
                    ::operator delete(slotItem);  // 0x005c63b3
                }
                *invSlot = 0;
            }
        }
        currentSlotIndex = currentSlotIndex + 1;
        invSlot = invSlot + 1;
    } while (currentSlotIndex < 0x1e);
    sourceSlotIndex = 8;
    currentSlotPtr = charInfo->InventoryBankItem;
    do {
        EQ_Container* container = (EQ_Container*)*currentSlotPtr;
        if (container != 0) {
            if (((char)container->Type == '\x01') && (slot = 0, 0 < container->Capacity)) {
                containerItemPtr = &container->items[0];
                do {
                    slotItem = (void*)*containerItemPtr;
                    if ((slotItem != 0) && (((EQ_Item*)slotItem)->ID == loreItemId)) {
                        ::operator delete(slotItem);  // 0x005c63b3
                        *containerItemPtr = 0;
                    }
                    slot = slot + 1;
                    containerItemPtr = containerItemPtr + 1;
                } while (slot < (int)(unsigned int)container->Capacity);
            }
            slotItem = (void*)*currentSlotPtr;
            if (((EQ_Item*)slotItem)->ID == loreItemId) {
                if (((EQ_Item*)slotItem)->Type == 1) {
                    if (slotItem != 0) {
                        ((EQ_Container*)slotItem)->~EQ_Container();   // ~EQ_Container 0x004cd789
                        goto LAB2;
                    }
                }
                else {
LAB2:
                    ::operator delete(slotItem);  // 0x005c63b3
                }
                *currentSlotPtr = 0;
            }
        }
        currentSlotPtr = currentSlotPtr + 1;
        sourceSlotIndex = sourceSlotIndex - 1;
        if (sourceSlotIndex == 0) {
            return 0;
        }
    } while (true);
}

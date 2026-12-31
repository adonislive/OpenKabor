#include "EQ_Item.h"
#include "EQ_Container.h"
#include "EQ_PC.h"

// 0x004f13d2 CheckDupLoreItems
// __cdecl, single int arg (charInfo)

int __cdecl DelLoreItemDup(EQ_PC* charInfo, int sourceSlotIndex, int containerSlotIndex, short loreItemId, EQ_Item* item);   // definer's C++ declaration; 0x004f1266

#pragma optimize("y", off)
extern "C" int __cdecl CheckDupLoreItems(int charInfo)   // 0x004f13d2
{
    int inventorySlotIndex = 0;
    EQ_Item** inventorySlotPtr = ((EQ_PC*)charInfo)->Inventory;
    do {
        EQ_Container* itemPtr = (EQ_Container*)*inventorySlotPtr;
        if (itemPtr != 0) {
            if (itemPtr->Type == 1) {
                int containerSlotIndex = 0;
                if (itemPtr->Capacity > 0) {
                    EQ_Item** containerItemPtr = &itemPtr->items[0];
                    do {
                        EQ_Item* containerItemData = *containerItemPtr;
                        if (containerItemData != 0) {
                            DelLoreItemDup((EQ_PC*)charInfo, inventorySlotIndex, containerSlotIndex,   // 0x004f1266
                                         containerItemData->ID, containerItemData);
                        }
                        containerSlotIndex++;
                        containerItemPtr++;
                    } while (containerSlotIndex < (int)itemPtr->Capacity);
                }
            }
            DelLoreItemDup((EQ_PC*)charInfo, inventorySlotIndex, -1,   // 0x004f1266
                         (*inventorySlotPtr)->ID, *inventorySlotPtr);
        }
        inventorySlotIndex++;
        inventorySlotPtr++;
    } while (inventorySlotIndex < 0x1e);
    return 0;
}
#pragma optimize("y", on)

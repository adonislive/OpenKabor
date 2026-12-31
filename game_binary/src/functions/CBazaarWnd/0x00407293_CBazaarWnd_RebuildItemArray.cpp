#include "CBazaarWnd.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"



// 0x00407293 CBazaarWnd_RebuildItemArray
// PPC's and MMOBUGS's list's name; ours: UpdateBazaarItemsFromInventory. It backs up the 80 Entries, clears them,
// rebuilds them from the trader's satchels in bags 22-29 through AddEquipmentToBazaarArray 0x004074c2, then restores each
// kept item's price and active flag. Caller: CBazaarWnd::HandleTraderMsg 0x00406f95.
void CBazaarWnd::RebuildItemArray()   // 0x00407293
{
    BazaarEntry backup[80];
    int inventorySlotOffset;
    int itemIndex;
    int bazaarItemCount;
    char isItemActive;
    int* destItemPtr;
    int* srcItemPtr;
    int* clearItemPtr;
    int itemCount;
    int value;

    bazaarItemCount = 0;
    int k = 0;
    itemCount = 0x50;
    do {
        backup[k].Price = Entries[k].Price;
        backup[k].ItemId = Entries[k].ItemId;
        backup[k].Item = Entries[k].Item;
        backup[k].Active = Entries[k].Active;
        k++;
        itemCount--;
    } while (itemCount != 0);

    int c = 0;
    value = 0x50;
    do {
        Entries[c].ItemId = 0;
        Entries[c].Item = 0;
        Entries[c].Price = 0;
        Entries[c].Active = 0;
        c++;
        value--;
    } while (value != 0);

    int slotIdx = 22;
    do {
        value = (int)g_pCharInfo->Inventory[slotIdx];
        if (value != 0 && ((EQ_Item*)value)->ID == 0x45eb &&
            (itemIndex = 0, ((EQ_Container*)value)->Capacity > 0)) {
            EQ_Item** itemSlot = &((EQ_Container*)value)->items[0];
            do {
                if (*itemSlot != 0) {
                    AddEquipmentToBazaarArray(*itemSlot, bazaarItemCount, 0); // 0x004074c2
                    bazaarItemCount++;
                }
                itemIndex++;
                itemSlot++;
            } while (itemIndex < (int)((EQ_Container*)value)->Capacity);
        }
        slotIdx++;
    } while (slotIdx < 30);

    int slot = 0;
    bazaarItemCount = 0x50;
    do {
        int i = 0;
        itemIndex = 0x50;
        do {
            if (Entries[slot].ItemId == backup[i].ItemId) {
                Entries[slot].Price = backup[i].Price;
                Entries[slot].Active = backup[i].Active;
                ToggleBzrItemActive(Entries[slot].ItemId, Entries[slot].Active); // 0x00407d7e
            }
            i++;
            itemIndex--;
        } while (itemIndex != 0);
        slot++;
        bazaarItemCount--;
    } while (bazaarItemCount != 0);
}

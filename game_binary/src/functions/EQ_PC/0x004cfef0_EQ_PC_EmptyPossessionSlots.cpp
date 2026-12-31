
// 0x004cfef0 EQ_PC_EmptyPossessionSlots
// MMOBUGS's list (EQClasses.cpp:4435) and PPC (EmptyPossessionSlots__5EQ_PCFv) name it; ours was InitializeInventorySlots. It
// clears the 30 inventory slots, their item ids and states.
#include "EQ_PC.h"
// 0x004cfef0
void EQ_PC::EmptyPossessionSlots() {
    int i = 30;
    _GAMEBUFFINFO* ba = InventoryItemState;
    short* sid = InventoryItemId;
    EQ_Item** inv = Inventory;
    do {
        *inv = 0;
        *sid = -1;
        ba->BuffType = 0;
        inv++;
        sid++;
        ba++;
        i--;
    } while(i);
    int bags = 9;
    short* bsid = BagItemId;
    _GAMEBUFFINFO* bba = BagItemState;
    do {
        int j = 10;
        do {
            *bsid = -1;
            bba->BuffType = 0;
            bsid++;
            bba++;
            j--;
        } while(j);
        bags--;
    } while(bags);
}

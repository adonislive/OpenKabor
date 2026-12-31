#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQ_Container.h"
// 0x004c358d EQ_Character_FindItemQty
// MMOBUGS's list (EQClasses.cpp:4162), Mac (__ZN12EQ_Character11FindItemQtyEss) and PPC name it, the same signature; ours was
// HasEnoughItemsForSpell. It counts the items with a given ID against the number needed. Caller: CastingRequirementsMet 0x004c5a5d.
#include "EQMisc.h"
   // 0x004f0bd4

#pragma optimize("y", off)

#include "EQ_Character.h"

// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::FindItemQty(short itemId, short requiredCount)
{
    short count = 0;
    char result = 0;
    for (int i = 0; i < 30; i++) {
        EQ_Container* item = (EQ_Container*)Inventory[i];
        if (!item) continue;
        char type = (char)item->Type;
        if (type == 1) {
            if (itemId == item->ID) return 1;
            for (int j = 0; j < item->Capacity; j++) {
                if (!(int)item->items[j]) continue;
                if (item->items[j]->ID != itemId) continue;
                if ((char)item->items[j]->Type == 0 && IsStackable((EQ_Item*)(int)item->items[j]) != 0) {   // 0x004f0bd4
 // IsStackable 0x004f0bd4
                    count += (((EQ_Equipment*)item->items[j])->StackCount - 1) / (char)((EQ_Equipment*)item->items[j])->MaxCharges + 1;
                } else {
                    count++;
                }
            }
        } else {
            if (item->ID == itemId) {
                if (type == 0 && IsStackable((EQ_Item*)(int)item) != 0) {   // 0x004f0bd4
 // IsStackable 0x004f0bd4
                    count += (((EQ_Equipment*)Inventory[i])->StackCount - 1) / (char)((EQ_Equipment*)Inventory[i])->MaxCharges + 1;
                } else {
                    count++;
                }
            }
        }
    }
    if (count >= requiredCount) result = 1;
    return result;
}
#pragma optimize("y", on)

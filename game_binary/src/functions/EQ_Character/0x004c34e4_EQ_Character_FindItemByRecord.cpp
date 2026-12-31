#include "EQ_Item.h"
#include "EQ_Container.h"
// 0x004c34e4 EQ_Character_FindItemByRecord
// MMOBUGS's list (EQClasses.cpp:4159), Mac (__ZN12EQ_Character16FindItemByRecordEsPsS0_) and PPC name it, the same signature;
// ours was FindItemBySpellId. It finds the inventory item with the given record ID (nothing here is a spell). Callers:
// ExpendItemCharge 0x004c36dc, CastingRequirementsMet 0x004c5a5d.

#include "EQ_Character.h"

#pragma optimize("y", off)
// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::FindItemByRecord(short spellId, short *outSlot, short *outSubSlot) {
    if (outSlot) *outSlot = -1;
    if (outSubSlot) *outSubSlot = -1;
    for (short slot = 0; slot <= 0x1d; slot++) {
        EQ_Container* item = (EQ_Container*)Inventory[(int)slot];
        if (!item) continue;
        if (item->ID == spellId) {
            if (outSlot) *outSlot = slot;
            return 1;
        }
        if (item->Type != 1) continue;
        short numContained = (short)item->Capacity;
        for (short sub = 0; sub < numContained; sub++) {
            EQ_Item* subItem = item->items[(int)sub];
            if (subItem && subItem->ID == spellId) {
                if (outSlot) *outSlot = slot;
                if (outSubSlot) *outSubSlot = sub;
                return 1;
            }
        }
    }
    return 0;
}
#pragma optimize("y", on)

#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
// 0x004c342a EQ_Character_FindItemByClass
// MMOBUGS's list (EQClasses.cpp:4156) and PPC (FindItemByClass__12EQ_CharacterFsPsPs, the same signature) name it; ours was
// FindItemBySkillId. It finds the first inventory item whose Skill (its item class) is the one given. Callers: UseSkill
// 0x004bdf2f, ExpendItemCharge 0x004c36dc.

#include "EQ_Character.h"

#pragma optimize("y", off)
// It returns unsigned char, as MMOBUGS declares it (ours returned char).
unsigned char EQ_Character::FindItemByClass(short skillType, short *outSlot, short *outSubSlot) {
    if (outSlot) *outSlot = -1;
    if (outSubSlot) *outSubSlot = -1;
    for (short slot = 0; slot <= 0x1d; slot++) {
        EQ_Item* item = Inventory[(int)slot];
        if (!item) continue;
        char containerType = (char)item->Type;
        if (containerType == 0) {
            if ((unsigned short)((EQ_Equipment*)item)->Skill == (unsigned short)skillType) {
                if (outSlot) *outSlot = slot;
                return 1;
            }
            continue;
        }
        if (containerType != 1) continue;
        short numContained = (short)((EQ_Container*)item)->Capacity;
        for (short sub = 0; sub < numContained; sub++) {
            EQ_Equipment* subItem = (EQ_Equipment*)(((EQ_Container*)item)->items[(int)sub]);
            if (!subItem) continue;
            if (subItem->Type != 0) continue;
            if ((unsigned short)subItem->Skill == (unsigned short)skillType) {
                if (outSlot) *outSlot = slot;
                if (outSubSlot) *outSubSlot = sub;
                return 1;
            }
        }
    }
    return 0;
}
#pragma optimize("y", on)

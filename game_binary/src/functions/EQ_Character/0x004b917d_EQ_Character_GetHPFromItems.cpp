#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
// 0x004b917d EQ_Character_GetHPFromItems
// PPC names it (GetHPFromItems__12EQ_CharacterFv); ours was CalculateBaseHP. It adds up the HP of the worn items; it is not a
// base. Callers: ResetCur_HP 0x004b910b, Cur_HP 0x004b912f, Max_HP 0x004b92ec.
// thiscall, no stack args, this=EDI. 3 nested loops.

#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004b917d

int EQ_Character::GetHPFromItems()
{
    int foundHPAugment = 0;
    int totalHPBonus = 0;
    int slotCounter = 0x14;
    EQ_Item** slot = &Inventory[1];
    do {
        EQ_Equipment* equipment = (EQ_Equipment*)*slot;
        if (equipment != 0 && equipment->Type == 0) {
            int itemHPBonus;
            if ((char)equipment->RecSkill == 0 && (char)equipment->RecLevel == 0) {
                itemHPBonus = equipment->Health;
                goto add1;
            }
            {
                EQPlayer* corpse = SpawnInfo;
                if (corpse == 0) goto cont1;
                unsigned char skill = corpse->SkillUsed((char)equipment->Skill); // 0x0050ba7e
                itemHPBonus = AntiTwinkAdj(equipment, equipment->Health, skill);
            }
        add1:
            totalHPBonus += itemHPBonus;
        }
    cont1:
        slot++;
        slotCounter--;
    } while (slotCounter != 0);

    EQPlayer* corpse2 = SpawnInfo;
    if (corpse2 != 0 && (char)(corpse2)->Type == 0) {
        slotCounter = 0x16 + (int)((char*)&slotCounter - (char*)&slotCounter);
        EQ_Item** aug = &Inventory[22];
        for (; slotCounter <= 0x1d; slotCounter++, aug++) {
            EQ_Item* augItem = *aug;
            if (augItem != 0 && augItem->Type == 0) {
                if (((EQ_Equipment*)augItem)->Skill == 0xe) {
                    totalHPBonus += ((EQ_Equipment*)augItem)->Health;
                    break;
                }
            } else if (*aug != 0 && (char)(*aug)->Type == 1) {
                int count = ((EQ_Container*)augItem)->Capacity;
                for (int idx = 0; idx < count; idx++) {
                    EQ_Equipment* containerItem = (EQ_Equipment*)(((EQ_Container*)augItem)->items[idx]);
                    if (containerItem != 0 && containerItem->Type == 0 && containerItem->Skill == 0xe) {
                        totalHPBonus += containerItem->Health;
                        foundHPAugment = 1;
                        break;
                    }
                }
                if (foundHPAugment) break;
            }
        }
    }

    if (totalHPBonus < 0) {
        totalHPBonus = 0;
    }
    return totalHPBonus;
}

#include "EQ_Equipment.h"
// 0x004baa95 EQ_Character_save_cold
// Twin: 0x004ba710 EQ_Character_save_magic (PASSED). FPO frame, total in EBP.
// int-based manual offsets, do-while(--count), result += in branches.

#include "EQPlayer.h"

#include "EQ_Character.h"
#include "EQPMInfo.h"

#pragma optimize("y", on)
// 0x004baa95
int EQ_Character::save_cold(int characterPtr)
{
    int result = basesave_cold();

    EQPlayer* e0 = SpawnInfo;
    if (e0 != 0 && (int)(e0)->ActorInfo != 0 && e0->ActorInfo->ActiveDiscipline == 0x1e) {
        unsigned char b = Level;
        result += 3;
        if (b > 0x22) result++;
        if (b > 0x28) result++;
        if (b > 0x2d) {
            int t = (int)b - 0x2d;
            if (t > 5) t = 5;
            result += t;
        }
    }

    int count = 0x14;
    EQ_Item** slot = &Inventory[1];
    do {
        EQ_Equipment* equip = (EQ_Equipment*)*slot;
        if (equip != 0 && equip->Type == 0) {
            if ((char)equip->RecSkill != 0 || (char)equip->RecLevel != 0) {
                EQPlayer* entity = SpawnInfo;
                if (entity != 0) {
                    unsigned char sk = entity->SkillUsed((char)equip->Skill); // 0x0050ba7e
                    result += AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->SaveCold, sk);
                }
            } else {
                result += (int)equip->SaveCold;
            }
        }
        slot++;
    } while (--count != 0);

    result += (int)GetFoodDrinkBonus(0xe, 8);   // 0x004ba538
    result += (int)GetFoodDrinkBonus(0xf, 8);   // 0x004ba538

    EQPlayer* e = SpawnInfo;
    if (e != 0 && (int)(e)->ActorInfo != 0 && (char)(e)->Type == 0) {
        result += GetAbility(9) * 2;
        result += GetAbility(0x89) * 2;
    }

    short s1 = TotalSpellAffects(0x2f, 1, (short*)(0));
    short s2 = TotalSpellAffects(0x6f, 1, (short*)(0));
    result += (short)(s1 + s2);

    e = SpawnInfo;
    if (e != 0 && (char)(e)->Type == 0) {
        unsigned char cls = Class;
        if (cls == CLASS_RANGER || cls == CLASS_BEASTLORD) {
            unsigned char lvl = Level;
            result += 4;
            if (lvl > 0x31) {
                result += (int)lvl - 0x31;
            }
        }
    }

    return CapStat(result, 8);   // 0x004ba483
}
#pragma optimize("", on)

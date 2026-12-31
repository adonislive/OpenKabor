#include "EQ_Equipment.h"
// 0x004bb127 EQ_Character_Sta - real C++
// Modeled on solved twin EQ_Character_Cha (0x004bb255) + Agi level block (0x004bb5d8)

#include "EQPlayer.h"

#include "EQ_PC.h"
// 0x004bb127

int EQ_Character::Sta()
{
    int total = 0;
    int count = 0x14;
    EQ_Item** slot = &Inventory[1];
    do {
        EQ_Equipment* equip = (EQ_Equipment*)*slot;
        if (equip != 0 && equip->Type == 0) {
            if ((char)equip->RecSkill != 0 || (char)equip->RecLevel != 0) {
                EQPlayer* entity = SpawnInfo;
                if (entity != 0) {
                    unsigned char sk = entity->SkillUsed((char)equip->Skill); // 0x0050ba7e
                    total += AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->Stamina, sk);
                }
            } else {
                total += (int)equip->Stamina;
            }
        }
        slot++;
    } while (--count != 0);

    total += (int)GetFoodDrinkBonus(0xe, 1);   // 0x004ba538
    total += (int)GetFoodDrinkBonus(0xf, 1);   // 0x004ba538

    EQPlayer* e = SpawnInfo;
    if (e != 0 && (int)(e)->ActorInfo != 0 && (char)(e)->Type == 0) {
        total += GetAbility(2) * 2;
        total += GetAbility(0x82) * 2;
    }

    e = SpawnInfo;
    if (e != 0 && (char)(e)->Type == 0) {
        short v = ((EQ_PC*)this)->Drunkness;
        if (v > 0x37) {
            short q = (short)((v - 0x28) / 16);
            if (q > 0)
                total += q;
        }
    }

    int spell = (int)TotalSpellAffects(7, 1, (short*)(0));
    int v = (int)BaseSTA + spell;
    return (this->*(int (EQ_Character::*)(int, int))&EQ_Character::CapStat)(v + total, 1);   // 0x004ba483 (definer returns short)
}

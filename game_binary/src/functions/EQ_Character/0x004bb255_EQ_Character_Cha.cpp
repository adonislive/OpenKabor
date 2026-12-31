#include "EQ_Equipment.h"
// 0x004bb255 EQ_Character_Cha - real C++

#include "EQPlayer.h"

#include "EQ_Character.h"
// 0x004bb255

int EQ_Character::Cha()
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
                    total += AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->Charisma, sk);
                }
            } else {
                total += (int)equip->Charisma;
            }
        }
        slot++;
    } while (--count != 0);

    total += (int)GetFoodDrinkBonus(0xe, 6);   // 0x004ba538
    total += (int)GetFoodDrinkBonus(0xf, 6);   // 0x004ba538

    EQPlayer* e = SpawnInfo;
    if (e != 0 && (int)(e)->ActorInfo != 0 && (char)(e)->Type == 0) {
        total += GetAbility(7) * 2;
        total += GetAbility(0x87) * 2;
    }

    int spell = (int)TotalSpellAffects(0xa, 1, (short*)(0));
    int v = (int)BaseCHA + spell;
    return (this->*(int (EQ_Character::*)(int, int))&EQ_Character::CapStat)(v + total, 6);   // 0x004ba483 (definer returns short)
}

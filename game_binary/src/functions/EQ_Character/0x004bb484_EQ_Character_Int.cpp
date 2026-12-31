#include "EQ_Equipment.h"
extern const double g_0x005e8660;   // 0x005e8660 .rdata 0.2 (const; shared with Wis 0x004bb726; defined in EQ_Character_data.cpp)
extern const double g_0x005e8668;   // 0x005e8668 .rdata 0.005 (const; shared with Wis 0x004bb726; defined in EQ_Character_data.cpp)
// 0x004bb484 EQ_Character_Int - real C++
// Twin: 0x004bb255 Cha / 0x004bb5d8 Agi structure. Int = caster stat with float
// cap clamp. EBP frame (optimize y off, like Agi). Constant 5 reused -> EDI cache.

#include "EQPlayer.h"

#include "EQ_PC.h"

#pragma optimize("y", off)
// 0x004bb484
int EQ_Character::Int()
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
                    total += AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->Intelligence, sk);
                }
            } else {
                total += (int)equip->Intelligence;
            }
        }
        slot++;
    } while (--count != 0);

    total += (int)GetFoodDrinkBonus(0xe, 5);   // 0x004ba538
    total += (int)GetFoodDrinkBonus(0xf, 5);   // 0x004ba538

    EQPlayer* e = SpawnInfo;
    if (e != 0 && (int)(e)->ActorInfo != 0 && (char)(e)->Type == 0) {
        total += GetAbility(5) * 2;
        total += GetAbility(0x85) * 2;
    }

    int spellAffect = (int)TotalSpellAffects(8, 1, (short*)(0));
    int statValue = (int)BaseINT + spellAffect + total;

    EQPlayer* e2 = SpawnInfo;
    if (e2 != 0 && (char)(e2)->Type == 0 && ((EQ_PC*)this)->Drunkness != 0) {
        double dval = statValue;
        double cap = 1.0 - (double)((EQ_PC*)this)->Drunkness * g_0x005e8668;   // 0x005e8638
        if (cap < g_0x005e8660)
            cap = g_0x005e8660;
        statValue = (int)(dval * cap);
    }
    return (this->*(int (EQ_Character::*)(int, int))&EQ_Character::CapStat)(statValue, 5);   // 0x004ba483 (definer returns short)
}
#pragma optimize("", on)

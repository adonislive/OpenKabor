#include "EQ_Equipment.h"
// 0x004bb34e EQ_Character_Dex - real C++
// Twin: 0x004bb5d8 EQ_Character_Agi (334B, PASSED). Dex differs: stat field 0xe7,
// attrType 3, GetAbility 4/0x84, TotalSpellAffects 5, Sta field 0xa6,
// CapStat 0x004ba483 idx 3, and NO encum_factor float multiply.

extern "C" short ApplyFatigue(unsigned short baseStat);  // 0x004bb87b (a stale C declaration: the call below reaches the member)

#include "EQPlayer.h"

#include "EQ_PC.h"

#pragma optimize("y", on)
// 0x004bb34e
int EQ_Character::Dex()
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
                    total += AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->Dexterity, sk);
                }
            } else {
                total += (int)equip->Dexterity;
            }
        }
        slot++;
    } while (--count != 0);

    total += (int)GetFoodDrinkBonus(0xe, 3);   // 0x004ba538
    total += (int)GetFoodDrinkBonus(0xf, 3);   // 0x004ba538

    EQPlayer* e = SpawnInfo;
    if (e != 0 && (int)(e)->ActorInfo != 0 && (char)(e)->Type == 0) {
        total += GetAbility(4) * 2;
        total += GetAbility(0x84) * 2;
    }

    e = SpawnInfo;
    if (e != 0 && (char)(e)->Type == 0) {
        short v = ((EQ_PC*)this)->Drunkness;
        if (v > 0x37) {
            int q = (v - 0x28) / 16;
            if (q > 0)
                total -= q;
        }
    }

    int spellAffect = (int)TotalSpellAffects(5, 1, (short*)(0));
    int staResult = (int)((short)ApplyFatigue((unsigned short)BaseDEX));   // 0x004bb87b
    int sum = staResult + spellAffect + total;
    return (this->*(int (EQ_Character::*)(int, int))&EQ_Character::CapStat)(sum, 3);   // 0x004ba483 (definer returns short)
}
#pragma optimize("", on)

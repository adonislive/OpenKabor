#include "EQ_Equipment.h"
// 0x004bafcb EQ_Character_Str - real C++
// Twin: 0x004bb34e Dex (PASSED). Str = physical stat, FPO frame, total in EBP.
// Differs: loop field 0xe4, attrType 0 (zero-cached in EBX), GetAbility 1/0x81,
// level block ADDS a short adj and has an else (field_90/10 + 9), TotalSpellAffects 4,
// Sta field 0xa0, CapStat 0x004ba483 idx 0.

extern "C" short ApplyFatigue(unsigned short baseStat);  // 0x004bb87b (a stale C declaration: the call below reaches the member)

#include "EQPlayer.h"

#include "EQ_PC.h"
#include "EQPMInfo.h"

#pragma optimize("y", on)
// 0x004bafcb
int EQ_Character::Str()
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
                    total += AntiTwinkAdj((EQ_Equipment*)((void*)equip), (int)equip->Strength, sk);
                }
            } else {
                total += (int)equip->Strength;
            }
        }
        slot++;
    } while (--count != 0);

    total += (int)GetFoodDrinkBonus(0xe, 0);   // 0x004ba538
    total += (int)GetFoodDrinkBonus(0xf, 0);   // 0x004ba538

    EQPlayer* e = SpawnInfo;
    if (e != 0 && (int)(e)->ActorInfo != 0 && (char)(e)->Type == 0) {
        total += GetAbility(1) * 2;
        total += GetAbility(0x81) * 2;
    }

    e = SpawnInfo;
    if (e != 0 && (char)(e)->Type == 0) {
        short v = ((EQ_PC*)this)->Drunkness;
        if (v > 0x37) {
            short adj = (v - 0x28) / 16;
            if (adj > 0)
                total += adj;
        } else {
            EQPMInfo* e84 = e->ActorInfo;
            if (e84 != 0 && e84->IsBerserk != 0) {
                total += (int)Level / 10 + 9;
            }
        }
    }

    int spellAffect = (int)TotalSpellAffects(4, 1, (short*)(0));
    int staResult = (int)((short)ApplyFatigue((unsigned short)BaseSTR));   // 0x004bb87b
    int sum = staResult + spellAffect + total;
    return (this->*(int (EQ_Character::*)(int, int))&EQ_Character::CapStat)(sum, 0);   // 0x004ba483 (definer returns short)
}
#pragma optimize("", on)

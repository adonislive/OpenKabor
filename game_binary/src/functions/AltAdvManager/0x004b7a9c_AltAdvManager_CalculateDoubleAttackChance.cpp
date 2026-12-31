
// 0x004b7a9c AltAdvManager_CalculateDoubleAttackChance
// MMOBUGS's list, Mac (__ZN13AltAdvManager27CalculateDoubleAttackChanceEP5EQ_PCih) and PPC name it; ours was
// CalculateArcheryBonusFromAbilities. Its one caller, 0x004bdb36, tests SKILL_DOUBLE_ATTACK and AAs 0xBA/0xBB, then adds this:
// the double-attack chance; nothing here is archery.
// Adjacent test+rank per ability (each value used 2x -> direct ESI materialization,
// like CalculateMaxStatAA). Identical rank tails tail-merge into one shared site.

#include "EQ_Character.h"
#include "AltAdvManager.h"
int AltAdvManager::CalculateDoubleAttackChance(EQ_Character* character, int archeryBaseChance, int arg3)   // 0x004b7a9c
{
    int abilityId = 0xba;
    int rank = 0;
    int bonus = 0;

    if (character->GetAbility(abilityId)) { // 0x004c3fb0
        archeryBaseChance = 500;
        rank = character->GetAbility(abilityId); // 0x004c3fb0
        goto compute;
    }
    ++abilityId;
    if (character->GetAbility(abilityId)) { // 0x004c3fb0
        archeryBaseChance = 500;
        rank = character->GetAbility(abilityId); // 0x004c3fb0
        goto compute;
    }
    abilityId = 0xbc;
    if (character->GetAbility(abilityId)) { // 0x004c3fb0
        rank = character->GetAbility(abilityId); // 0x004c3fb0
        goto compute;
    }
    ++abilityId;
    if (character->GetAbility(abilityId)) { // 0x004c3fb0
        rank = character->GetAbility(abilityId); // 0x004c3fb0
    }
compute:

    switch (rank) {
        case 1: bonus = 3; break;
        case 2: bonus = 6; break;
        case 3: bonus = 9; break;
        case 4: bonus = 12; break;
        case 5: bonus = 15; break;
    }

    return bonus * archeryBaseChance / 100;
}

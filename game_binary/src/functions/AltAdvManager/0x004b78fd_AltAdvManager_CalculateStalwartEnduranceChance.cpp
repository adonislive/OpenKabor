
// 0x004b78fd AltAdvManager_CalculateStalwartEnduranceChance
#include "EQMisc.h"
#include "StringTable.h"   // the constants this file now names

#include "EQ_Character.h"

#include "AltAdvManager.h"
int AltAdvManager::CalculateStalwartEnduranceChance(EQ_Character* character)   // 0x004b78fd
{
    int chance = 0;
    int ability = character->GetAbility(0xDE); // 0x004c3fb0
    switch (ability) {
        case 1: chance = 25; break;
        case 2: chance = 50; break;
        case 3: chance = 75; break;
    }
    int roll = RandNbr() % 100 + 1;
    if (roll <= chance) {
        token_string_to_client(character, (int)(STR_AVOID_STUN), (int)(10), (short)(0));
        return 1;
    }
    return 0;
}

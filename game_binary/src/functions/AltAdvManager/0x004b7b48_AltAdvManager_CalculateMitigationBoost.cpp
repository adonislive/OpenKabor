
// 0x004b7b48 AltAdvManager_CalculateMitigationBoost

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "AltAdvManager.h"
int AltAdvManager::CalculateMitigationBoost(EQ_Character* character, int baseAcValue)   // 0x004b7b48
{
    int result = 0;
    int pct = 0;
    if (character->SpawnInfo && character->SpawnInfo->ActorInfo) {
        int level = character->GetAbility(0x21); // 0x004c3fb0
        switch (level) {
        case 1: pct = 2; break;
        case 2: pct = 5; break;
        case 3: pct = 10; break;
        }
        if (character->GetAbility(0x78)) // 0x004c3fb0
            pct += 2;
        int lv98 = character->GetAbility(0x98); // 0x004c3fb0
        if (lv98)
            pct = pct + lv98 * 3;
        result = pct * baseAcValue / 100;
    }
    return result;
}

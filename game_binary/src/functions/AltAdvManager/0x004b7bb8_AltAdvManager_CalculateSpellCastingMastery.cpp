
// 0x004b7bb8 AltAdvManager_CalculateSpellCastingMastery

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "AltAdvManager.h"
int AltAdvManager::CalculateSpellCastingMastery(EQ_Character* character)   // 0x004b7bb8
{
    int masteryBonus = 0;
    if (character) {
        EQPlayer* ptr = character->SpawnInfo;
        if (ptr) {
            if (ptr->ActorInfo) {
                int rank = character->GetAbility(0x14); // 0x004c3fb0
                if (rank == 1) {
                    masteryBonus = 2;
                } else if (rank == 2) {
                    masteryBonus = 5;
                } else if (rank == 3) {
                    masteryBonus = 10;
                }
            }
        }
    }
    return masteryBonus;
}

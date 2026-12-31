
// 0x004b79ab AltAdvManager_CalculateSingingMasteryMod
// MMOBUGS's list (the first of the two, two arguments), Mac (__ZN13AltAdvManager26CalculateSingingMasteryModEP5EQ_PCi) and PPC
// name it; ours had the two names swapped (this was CalculateInstrumentMasteryMod, now 0x004b7a1a's). With no instrument
// modifier given it starts from the player's BardSongModifier, then adds the AA 0x76 bonus. Caller: CalculateBardSongMod 0x004c589a.

#include "EQ_Character.h"
#include "EQPlayer.h"
#include "AltAdvManager.h"
#include "EQPMInfo.h"
int AltAdvManager::CalculateSingingMasteryMod(EQ_Character* character, int currentModifier)   // 0x004b79ab
{
    int result = 0;
    if (character) {
        EQPlayer* spawn = character->SpawnInfo;
        if (spawn && spawn->ActorInfo) {
            if (character->GetAbility(0x76)) { // 0x004c3fb0
                if (currentModifier == 0)
                    result = character->SpawnInfo->ActorInfo->BardSongModifier;
                int level = character->GetAbility(0x76); // 0x004c3fb0
                if (level == 1)
                    result += 2;
                else if (level == 2)
                    result += 4;
                else if (level == 3)
                    result += 6;
            }
        }
    }
    return result;
}

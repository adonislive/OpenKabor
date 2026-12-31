// 0x004b755b AltAdvManager_IsAbilityReady

#include <time.h>  // time (the real C runtime header)
// 0x004b755b AltAdvManager_IsAbilityReady
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
char AltAdvManager::IsAbilityReady(EQ_PC* charInfo, int* abilityId, int* timeRemaining)   // 0x004b755b
{
    if (charInfo != 0) {
        int id = *abilityId;
        if (id > 0 && id < 0xE3) {
            unsigned int timer = GetCalculatedTimer(charInfo, id); // 0x004b761a
            if (timer <= 0) {
                if (timeRemaining)
                    *timeRemaining = 0;
                return 1;
            }

            int lastUsed = Abilities[*abilityId]->LastUsedTime;
            int currentTime = time(0);  // 0x005c664d
            int timer2 = GetCalculatedTimer(charInfo, *(short*)abilityId); // 0x004b761a
            if (timeRemaining) {
                *timeRemaining = timer2 - currentTime + lastUsed;
            }
            if (timer2 + lastUsed <= currentTime)
                return 1;
            return 0;
        }
    }
    return 0;
}

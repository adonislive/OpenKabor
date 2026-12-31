#include <stdio.h>  // sprintf (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
// 0x00501077 HandleOtherHitsMeMode
// Same template as v16 of HandleMyHitsMode

extern "C" unsigned char g_0x008092d8;
#include "CChatManager.h"

void __cdecl eqlog(const char* msg);   // definer's C++ declaration; 0x005240dc

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void __cdecl HandleHitsMode(ahit* hits, int* currentHitIndex, int maxHitEntries, char* message, char* attackType, char* target, char* source, int damage);   // 0x00500e56; _HandleHitsMode

#pragma optimize("y", off)
extern "C" void __cdecl HandleOtherHitsMeMode(char* combatMessage, char* attackType,   // 0x00501077
                                      char* targetName, char* sourceName, int damageAmount)
{
    int zero = 0;
    char messageBuffer[256];
    char damageBuffer[16];
    int mode;

    if (g_bNewUI != zero) {
        mode = g_pChatManager->OtherHitsMeMode;   // 0x0063d5d0
        switch (mode) {
        case 0:
            g_pEverQuest->dsp_chat(combatMessage, 0x10a, zero); // 0x00537f99
            break;
        case 1:
            sprintf(damageBuffer, (char*)"%d", damageAmount);  // 0x005c5f6c; 0x005fb348
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_HIT_FOR_OTHER_HITS_ME), sourceName, attackType, (char*)(damageBuffer), 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(messageBuffer, 0x10a, zero); // 0x00537f99
            break;
        case 2:
            sprintf(damageBuffer, (char*)"%d", damageAmount);  // 0x005c5f6c; 0x005fb348
            g_pEverQuest->dsp_chat(damageBuffer, 0x10a, zero); // 0x00537f99
            break;
        }
        if (is_logging_enabled == 1 && damageAmount > -0x29) {
            eqlog(combatMessage);   // 0x005240dc
        }
        return;
    }

    HandleHitsMode(s_aOtherHitsMe, &s_iCurrOtherHitsMe, 0xf, combatMessage, attackType,   // 0x00500e56
                 targetName, sourceName, damageAmount);
    if (OtherHitsMe.Mode <= 1) return;
    if (is_logging_enabled == 1 && damageAmount > -0x29) {
        eqlog(combatMessage);   // 0x005240dc
    }
}
#pragma optimize("y", on)

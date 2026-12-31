#include "CDisplay.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"
// 0x00435f28 GetSpellCastingTime
// Zeal calls this address as "GetSpellCastingTime() in client" (game_functions.cpp:37-39); Mac
// (__Z19GetSpellCastingTimev) and PPC (GetSpellCastingTime__Fv). One of the Suite_EQ module's free functions.
extern "C" bool IsValidSpellIndex(int);  // 0x004d79ea; IsValidSpellIndex

unsigned int __cdecl GetSpellCastingTime()   // 0x00435f28
{
    unsigned int castingTimePercentage = 0xffffffff;
    if (g_pSelf != 0) {
        EQPMInfo* actor = g_pSelf->ActorInfo;
        if (IsValidSpellIndex((int)(actor)->CastingSpellId) && g_pCharInfo != 0) {   // 0x004d79ea
            EQPMInfo* selfActor = g_pSelf->ActorInfo;
            int spellId = (int)(selfActor)->CastingSpellId;
            EQ_Spell* spellData;
            if (spellId < 0 || spellId >= 4000) {
                spellData = g_pSpellManager->DefaultSpell;
            } else {
                spellData = g_pSpellManager->Spells[spellId];
            }
            if (spellData != 0 && ((char)g_pCharInfo->Class != CLASS_BARD || (int)(selfActor)->CastingTimeout != 0)) {
                unsigned int castingTimeout = selfActor->CastingTimeout;
                unsigned int timer = g_pDisplay->GameTimeMs;
                if (timer <= castingTimeout &&
                    ((unsigned int)spellData->CastTime > 0 || (int)(selfActor)->CastingSpellCastTime != 0)) {
                    unsigned int flags = selfActor->CastingSpellCastTime;
                    unsigned int castTime = flags != 0 ? flags : (unsigned int)spellData->CastTime;
                    castingTimePercentage = (castingTimeout * 1000 - timer * 1000) / castTime;
                    if ((int)castingTimePercentage < 0) {
                        castingTimePercentage = 0;
                    }
                    if ((int)castingTimePercentage > 1000) {
                        castingTimePercentage = 1000;
                    }
                }
            }
        }
    }
    return castingTimePercentage;
}

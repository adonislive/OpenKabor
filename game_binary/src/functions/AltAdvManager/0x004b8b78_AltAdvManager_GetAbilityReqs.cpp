#include "EQ_PC.h"
// 0x004b8b78 AltAdvManager::GetAbilityReqs
// Exp7: else-if chain, NO explicit returns -- cases fall through to function end
// (the idiom of EQ_Requestor::ProcessButton 0x00496acd). Tests whether fall-through changes merge to backward.

#include <stdlib.h>  // _itoa (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#pragma optimize("y", off)

extern "C" int g_0x008060d4;
extern "C" int g_0x00806154;



#include "StringTable.h"
#include "EQ_Character.h"

#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
void AltAdvManager::GetAbilityReqs(char* outputBuffer, int abilityId)   // 0x004b8b78
{
    int zero = 0;
    if (g_pCharInfo == (EQ_PC*)zero) return;
    if (abilityId   <= zero) return;
    if (abilityId   >= 0xe3) return;

    if (abilityId == 0x58) {
        sprintf(outputBuffer, g_pStringTable->getString(STR_REQUIREMENTS_LEVEL_60_MUST_SPEND_12, (bool*)(zero)));  // 0x007f9490; 0x005c5f6c; 0x00550efe
    } else if (abilityId == 0x77) {
        sprintf(outputBuffer, g_pStringTable->getString(STR_REQUIREMENTS_LEVEL_59_MUST_HAVE_IMPROVED, (bool*)(zero)));  // 0x007f9490; 0x005c5f6c; 0x00550efe
    } else {
        AltAdvEntry** slot = &Abilities[abilityId];
        short prereqId = (*slot)->RequiredAbility;
        if (prereqId == -1) {
            sprintf(outputBuffer, g_pStringTable->getString(STR_REQUIREMENTS_LEVEL_55_MUST_SPEND_6, (bool*)(zero)));  // 0x007f9490; 0x005c5f6c; 0x00550efe
        } else if (prereqId == -2) {
            sprintf(outputBuffer, g_pStringTable->getString(STR_REQUIREMENTS_LEVEL_59_MUST_SPEND_12, (bool*)(zero)));  // 0x007f9490; 0x005c5f6c; 0x00550efe
        } else if (prereqId != 0) {
            if ((*slot)->Type == 3 && Abilities[prereqId]->Type == 1) {
                build_token_string_PARAM(outputBuffer, (int)(STR_REQUIREMENTS_LEVEL_59_MUST_SPEND_12_ABILITY), (char*)(g_pStringTable->getString(Abilities[(*slot)->RequiredAbility]->LabelId, (bool*)(zero))), (char*)(_itoa((*slot)->RequiredRank, (char*)(&g_0x00806154), 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00550efe */ /* 0x005d65ab */;   // 0x007f9490
            } else {
                build_token_string_PARAM(outputBuffer, (int)(STR_REQUIREMENTS_LEVEL_AT_LEVEL), (char*)(_itoa(GetAALevelNeeded(g_pCharInfo, abilityId), (char*)(&g_0x00806154), 10)), (char*)(g_pStringTable->getString(Abilities[(*slot)->RequiredAbility]->LabelId, (bool*)(zero))), (char*)(_itoa((*slot)->RequiredRank, (char*)(&g_0x008060d4), 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab; 0x004b805e */ /* 0x00550efe */ /* 0x005d65ab */;   // 0x007f9490
            }
        } else {
            build_token_string_PARAM(outputBuffer, (int)(STR_REQUIREMENTS_LEVEL_NO_PREVIOUS_ABILITY_REQUIREMENTS), (char*)(_itoa(GetAALevelNeeded(g_pCharInfo, abilityId), (char*)(&g_0x00806154), 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab; 0x004b805e */;
        }
    }
}

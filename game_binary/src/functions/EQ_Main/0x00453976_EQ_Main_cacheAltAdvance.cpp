#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, memset (the real C runtime header)
// 0x00453976 EQ_Main_cacheAltAdvance



#include "EQ_Main.h"


#include "StringTable.h"


#include "EQ_Character.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "EQPMInfo.h"
void EQ_Main::cacheAltAdvance()   // 0x00453976
{
    int abilityIndex;
    char tempBuffer[256];
    char abilityRequirements[256];
    char* text;
    int generalAbilityCount;
    int archetypeAbilityCount;
    int classAbilityCount;
    unsigned int minutes;
    short value;
    int result;
    unsigned short classVal;
    unsigned int reuseTimer;
    char* abilityText;
    int abilityId;
    int finalIdx;
    char* line;
    int strId;

    if (!((char)g_pCharInfo->Expansions & 4) && (char)g_pSelf->IsGameMaster == 0)
        return;
    if (g_pCharInfo == 0)
        return;
    if (g_pCharInfo->SpawnInfo == 0)
        return;
    if ((int)((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo == 0)
        return;

    memset(AltAdvList, 0, 0xcc);  // 0x005c6810
    generalAbilityCount = 0;
    archetypeAbilityCount = 0;
    AltAdvExpPercent = (unsigned char)g_pCharInfo->AlternateAdvancementShareOfExpPercent;
    classAbilityCount = 0;
    classVal = g_pCharInfo->Class;
    AltAdvPointsSpent = 0;

    abilityIndex = 0;
    do {
        if (abilityIndex != 0x8d
            && g_pAltAdvManager->AbilitiesByClass(classVal, abilityIndex) != 0 // 0x004b8231
            && g_pAltAdvManager->Abilities[(short)abilityIndex]->Enabled != 0) {
            result = g_pAltAdvManager->GetAALevelNeeded(g_pCharInfo, abilityIndex); // 0x004b805e
            switch (result) {
            case 0x33: {
                int i = (short)generalAbilityCount;
                AltAdvList[0][i][0] = (short)abilityIndex;
                short ct = g_pAltAdvManager->CanTrainAbility(g_pCharInfo, abilityIndex); // 0x004b812a
                AltAdvList[0][i][1] = ct;
                generalAbilityCount++;
                break;
            }
            case 0x37: {
                int i = (short)archetypeAbilityCount;
                AltAdvList[1][i][0] = (short)abilityIndex;
                short ct = g_pAltAdvManager->CanTrainAbility(g_pCharInfo, abilityIndex); // 0x004b812a
                AltAdvList[1][i][1] = ct;
                archetypeAbilityCount++;
                break;
            }
            case 0x3b: {
                int i = (short)classAbilityCount;
                AltAdvList[2][i][0] = (short)abilityIndex;
                short ct = g_pAltAdvManager->CanTrainAbility(g_pCharInfo, abilityIndex); // 0x004b812a
                classAbilityCount++;
                AltAdvList[2][i][1] = ct;
                break;
            }
            }
            result = g_pAltAdvManager->TotalPointsInSkill( // 0x004b78a9
                        ((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[abilityIndex],
                        abilityIndex);
            AltAdvPointsSpent += result;
        }
        abilityIndex++;
    } while (abilityIndex < 0xe3);

    value = AltAdvTab;
    result = -1;
    switch (value) {
    case 0x191: result = 0; strcpy(AltAdvTitle, "General Abilities"); break;  // 0x005c63c0; 0x006000dc
    case 0x192: result = 1; strcpy(AltAdvTitle, "Archetype Abilities"); break;  // 0x005c63c0; 0x006000f0
    case 0x193: result = 2; strcpy(AltAdvTitle, "Class Specific Abilities"); break;  // 0x005c63c0; 0x00600104
    default:    strcpy(AltAdvTitle, "Ability Name"); break;  // 0x005c63c0; 0x00600120
    }

    AltAdvTrainDisabled = 0;
    value = AltAdvSelected;
    if (value <= -1
        || AltAdvList[result][value][0] <= 0
        || AltAdvList[result][value][1] == 0) {
        AltAdvTrainDisabled = 1;
    }
    AltAdvHotkeyEnabled = 0;
    if (value > -1) {
        result = AltAdvList[result][value][0];
        if (result != 0
            && (char)((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[result] != 0
            && g_pAltAdvManager->Abilities[(short)result]->ReuseTimer != 0) {
            AltAdvHotkeyEnabled = 1;
        }
    }

    text = AltAdvText[0];
    memset(text, 0, 0x800);  // 0x005c6810
    strcpy(text, "Click an ability's name for more information.");  // 0x005c63c0; 0x006000ac
    strcpy(AltAdvText[1], "Press \"Train\" to train the selected ability.");  // 0x005c63c0; 0x0060007c
    strcpy(AltAdvText[2], "Press \"Make Hotkey\" to make a hotkey for the selected ability.");  // 0x005c63c0; 0x0060003c
    if (AltAdvSelected == -1)
        return;
    abilityId = AltAdvList[AltAdvTab - 0x191][AltAdvSelected][0];
    if (abilityId == 0)
        return;
    reuseTimer = g_pAltAdvManager->Abilities[(short)abilityId]->ReuseTimer;
    if (reuseTimer > 0) {
        unsigned int secs;
        minutes = reuseTimer / 0x3c;
        secs = reuseTimer % 0x3c;
        if (minutes == 0) {
            sprintf(text, "Type: Activated, Refresh Time: %02d secs.", secs);  // 0x005c5f6c; 0x00600010
        } else if (secs == 0) {
            sprintf(text, "Type: Activated, Refresh Time: %d mins.", minutes);  // 0x005c5f6c; 0x005fffe8
        } else {
            sprintf(text, "Type: Activated, Refresh Time: %d mins, %02d secs.", minutes, secs);  // 0x005c5f6c; 0x005fffb4
        }
    } else {
        sprintf(text, "This is a passive ability; it does not need to be activated.");  // 0x005c5f6c; 0x005fff74
    }

    if (g_pCharInfo->IsGameMaster != 0) {
        sprintf(tempBuffer, "(ID#%d) %s", abilityId, (int)text);  // 0x005c5f6c; 0x005fff68
        strcpy(text, tempBuffer);  // 0x005c63c0
    }

    g_pAltAdvManager->GetAbilityReqs(abilityRequirements, abilityId); // 0x004b8b78
    result = AltAdvWin.Width;
    AltAdvWin.Changed = 0;
    classAbilityCount = 0;
    result -= 0x1e;
    if (WordWrap(AltAdvText[1], abilityRequirements, result, 0xe, &classAbilityCount)) { // 0x00453dd4
        WordWrap(AltAdvText[2], abilityRequirements, result, 0xe, &classAbilityCount); // 0x00453dd4
    } else {
        AltAdvText[2][0] = 0;
    }

    strId = g_pAltAdvManager->Abilities[(short)abilityId]->DescriptionId;
    abilityText = g_pStringTable->getString(strId, 0); // 0x007f9490; 0x00550efe
    classAbilityCount = 0;
    finalIdx = 3;
    line = AltAdvText[3];
    while (finalIdx < 8) {
        if (!WordWrap(line, abilityText, result, 0xe, &classAbilityCount)) // 0x00453dd4
            return;
        finalIdx++;
        line += 0x100;
    }
}

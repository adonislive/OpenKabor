#include "CButtonWnd.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQMisc.h"   // gPlanesOfPowerEnabled, gLuclinEnabled
extern int g_0x007cf1f0; // g_skillsNeedRefresh
extern int g_0x007cf1f4; // g_inventoryNeedRefresh
#include "CListWnd.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
#include "CAAWnd.h"
// 0x0040132e CAAWnd_Update
// __thiscall, this=EDI (/Ot), SEH (local CXStr dtor via __EH_prolog), zero cache EBX
#include "Interlocked.h"

extern "C" char g_0x0062ffe0[]; // "" empty


#include "CXStr.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

#include "CStaticTextTemplate.h"   // SetText 0x0057e440





void CAAWnd::Update()
{
    CXStr str;
    char buf[1024];
    CAAWnd* windowPtr = this;

    unsigned char level = g_pCharInfo->Level;
    int currentAAPercent = (unsigned char)g_pCharInfo->AlternateAdvancementShareOfExpPercent;

    if (currentAAPercent != this->CachedAAPercent) {
        this->CachedAAPercent = currentAAPercent;
        sprintf(buf, "%d%%", currentAAPercent);  // 0x005c5f6c; 0x005fb354
        str = (const char*)buf;   // CXStr::operator=(const char*) 0x00576190
        if (this->ExpCount) {
            this->ExpCount->SetText(str);   // 0x0057e440
        }
    }

    if ((CButtonWnd*)this->LessExpButton) {
        int en;
        if (currentAAPercent > 0 && level > 0x32 && (gLuclinEnabled != 0 || gPlanesOfPowerEnabled != 0))   // 0x007cf1f4; 0x007cf1f0
            en = 1;
        else
            en = 0;
        ((CButtonWnd*)this->LessExpButton)->IsEnabled = en;
    }
    if ((CButtonWnd*)this->MoreExpButton) {
        int en;
        if (currentAAPercent < 100 && level > 0x32 && (gLuclinEnabled != 0 || gPlanesOfPowerEnabled != 0))   // 0x007cf1f4; 0x007cf1f0
            en = 1;
        else
            en = 0;
        ((CButtonWnd*)this->MoreExpButton)->IsEnabled = en;
    }

    int totalPoints = 0;
    int outerIdx = 0;
    if (this->NumGroups > 0) {
        do {
            int innerIdx;
            if (Lists[outerIdx] != 0 && ListCount[outerIdx] > (innerIdx = 0)) {
                do {
                    int abilityId = Abilities[outerIdx][innerIdx][0];
                    int row = Abilities[outerIdx][innerIdx][1];
                    int entryField = g_pAltAdvManager->Abilities[(short)abilityId]->MaxRank;
                    int curLevel = ((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[abilityId];
                    sprintf(buf, "%d/%d", curLevel, entryField);  // 0x005c5f6c; 0x005fb34c
                    str = (const char*)buf;   // CXStr::operator=(const char*) 0x00576190
                    Lists[outerIdx]->SetItemText(row, 1, str); // 0x00579dc0

                    int cost = g_pAltAdvManager->GetNextAbilityCost(curLevel, abilityId); // 0x004b7802
                    if (curLevel < (int)g_pAltAdvManager->Abilities[(short)abilityId]->MaxRank) {
                        sprintf(buf, "%d", cost);  // 0x005c5f6c; 0x005fb348
                    } else {
                        sprintf(buf, g_0x0062ffe0);  // 0x005c5f6c
                    }
                    str = (const char*)buf;   // CXStr::operator=(const char*) 0x00576190
                    Lists[outerIdx]->SetItemText(row, 2, str); // 0x00579dc0

                    totalPoints += g_pAltAdvManager->TotalPointsInSkill( // 0x004b78a9
                        ((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[abilityId],
                        abilityId);

                    if (g_pAltAdvManager->CanTrainAbility(g_pCharInfo, abilityId)) { // 0x004b812a
                        Lists[outerIdx]->SetItemColor(row, 0, -1); // 0x00579eb0
                        Lists[outerIdx]->SetItemColor(row, 1, -1); // 0x00579eb0
                        Lists[outerIdx]->SetItemColor(row, 2, -1); // 0x00579eb0
                    } else {
                        Lists[outerIdx]->SetItemColor(row, 0, 0xffc0c0c0); // 0x00579eb0
                        Lists[outerIdx]->SetItemColor(row, 1, 0xffc0c0c0); // 0x00579eb0
                        Lists[outerIdx]->SetItemColor(row, 2, 0xffc0c0c0); // 0x00579eb0
                    }

                    innerIdx++;
                } while (innerIdx < ListCount[outerIdx]);
            }
            outerIdx++;
        } while (outerIdx < windowPtr->NumGroups);
    }

    int aaExp = g_pCharInfo->AlternateAdvancementUnspent;
    if (windowPtr->CachedAAExp != aaExp) {
        windowPtr->CachedAAExp = aaExp;
        sprintf(buf, "%d", aaExp);  // 0x005c5f6c; 0x005fb348
        str = (const char*)buf;   // CXStr::operator=(const char*) 0x00576190
        if (windowPtr->CurrentCount) {
            windowPtr->CurrentCount->SetText(str);   // 0x0057e440
        }
    }

    if (totalPoints != windowPtr->CachedTotalPoints) {
        windowPtr->CachedTotalPoints = totalPoints;
        sprintf(buf, "%d", totalPoints);  // 0x005c5f6c; 0x005fb348
        str = (const char*)buf;   // CXStr::operator=(const char*) 0x00576190
        if (windowPtr->TotalCount) {
            windowPtr->TotalCount->SetText(str);   // 0x0057e440
        }
    }

    windowPtr->UpdateSelected(); // 0x00401789
}

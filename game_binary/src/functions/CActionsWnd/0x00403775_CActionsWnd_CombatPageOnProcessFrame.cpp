#include "CDisplay.h"
#include "EQPlayer.h"
#include "CButtonWnd.h"
// 0x00403775 CActionsWnd_CombatPageOnProcessFrame
// Our earlier name: UpdateAbilitiesPageButtonStates, which named the wrong page: it checks or unchecks the combat page's melee and range attack buttons and its four ability buttons (ACP_AbilityButton). CombatPageOnProcessFrame is the name in Mac, PPC and MMOBUGS's list (EQClasses.cpp).
// Adapted from twin 0x004035ac

extern "C" unsigned char g_0x007cd844;  // RangeAttackReady
extern "C" unsigned char g_0x007cd7e0[];  // DoAbilityAvailable
extern "C" short g_0x007d0264[4];  // ability array
#include "SkillManager.h"



#include "CActionsWnd.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_DoAbilityList
int CActionsWnd::CombatPageOnProcessFrame()   // 0x00403775
{
    if (g_PrimaryAttackReady == 0) {   // 0x007cd844
        MeleeAttackButton->SetCheck(1); // 0x00595790
        RangeAttackButton->SetCheck(1); // 0x00595790
    } else {
        MeleeAttackButton->SetCheck(0); // 0x00595790
        RangeAttackButton->SetCheck(0); // 0x00595790
    }

    short* p = &g_DoAbilityList[0];
    int walkIdx = 0;

    while ((int)p < (int)&g_DoAbilityList[4]) {
        int id = *p;
        if (id != -1) {
            if (id < 0x64) {
                SkillManager* entry = SkillDict[id];
                if (entry->AltTimer == 2) {
                    if (g_AltTimerReady == 0) ACP_AbilityButton[walkIdx]->SetCheck(1); // 0x007cd846; 0x00595790
                    else ACP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
                    goto next;
                }
                if (g_DoAbilityAvailable[id] == 0) ACP_AbilityButton[walkIdx]->SetCheck(1); // 0x007cd7e0; 0x00595790
                else ACP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
                goto next;
            }
            if (id == 0x6f) {
                if (g_AltTimerReady == 0) ACP_AbilityButton[walkIdx]->SetCheck(1); // 0x007cd846; 0x00595790
                else ACP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
                goto next;
            }
            {
                EQPMInfo* a = g_pSelf->ActorInfo;
                int b = g_pDisplay->GameTimeMs;
                if ((unsigned)b < (unsigned)(int)a->RecastTimeout[9]) ACP_AbilityButton[walkIdx]->SetCheck(1); // 0x00595790
                else ACP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
            }
        next:
            ;
        }
        walkIdx++;
        p++;
    }
    return 0;
}

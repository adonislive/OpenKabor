#include "CDisplay.h"
#include "CActionsWnd.h"
extern "C" unsigned char g_0x007cd844[];   // container of the data around 0x007cd844
#include "CButtonWnd.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x004035ac CActionsWnd_AbilitiesPageOnProcessFrame - 127B
// Our descriptive name: UpdateAbilityButtonStates. Each frame it checks or unchecks the abilities page's six ability buttons (AAP_AbilityButton) by whether each ability is ready. AbilitiesPageOnProcessFrame is the name in Mac, PPC and MMOBUGS's list (EQClasses.cpp).
// Combat check body lexically first (== 2 body)

extern "C" short g_0x007d026c[6];
#include "SkillManager.h"
#include "EQMisc.h"   // g_AbilityList
extern "C" unsigned char g_0x007cd7e0[];



int CActionsWnd::AbilitiesPageOnProcessFrame()   // 0x004035ac
{
    short* p = &g_AbilityList[0];
    int walkIdx = 0;

    while ((int)p < (int)&g_AbilityList[6]) {
        int id = *p;
        if (id != -1) {
            if (id < 0x64) {
                SkillManager* entry = SkillDict[id];
                if (entry->AltTimer == 2) {
                    // combat check body lexically first
                    if (g_AltTimerReady == 0) AAP_AbilityButton[walkIdx]->SetCheck(1); // 0x007cd846; 0x00595790
                    else AAP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
                    goto next;
                }
                // !=2: states check
                if (g_DoAbilityAvailable[id] == 0) AAP_AbilityButton[walkIdx]->SetCheck(1); // 0x007cd7e0; 0x00595790
                else AAP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
                goto next;
            }
            if (id == 0x6f) {
                // combat check
                if (g_AltTimerReady == 0) AAP_AbilityButton[walkIdx]->SetCheck(1); // 0x007cd846; 0x00595790
                else AAP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
                goto next;
            }
            {
                EQPMInfo* a = g_pSelf->ActorInfo;
                int b = g_pDisplay->GameTimeMs;
                if ((unsigned)b < (unsigned)(int)a->RecastTimeout[9]) AAP_AbilityButton[walkIdx]->SetCheck(1); // 0x00595790
                else AAP_AbilityButton[walkIdx]->SetCheck(0); // 0x00595790
            }
        next:
            ;
        }
        walkIdx++;
        p++;
    }
    return 0;
}

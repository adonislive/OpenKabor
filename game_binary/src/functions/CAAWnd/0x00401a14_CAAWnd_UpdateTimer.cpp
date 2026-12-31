#include "CButtonWnd.h"
#include "CAAWnd.h"
#include "EQ_PC.h"
#include "AltAdvManager.h"
// 0x00401a14 CAAWnd_UpdateTimer
// __thiscall, this=ESI, EBP frame, EBX=zero cache (7 uses)
// branches=10, loops=0, calls=6, SEH=N
// CXStr R4: empty destructor body + implicit conversion = arg-slot construction, no SEH

#pragma optimize("y", off)

extern "C" char g_0x0062ffe0[];   // EmptyStringValue ""

extern "C" int  sprintf(char*, const char*, ...);

#include "CXStr.h"


#include "StringTable.h"






#include "EQPlayer.h"
#include "EQPMInfo.h"
void CAAWnd::UpdateTimer()   // 0x00401a14
{
    int timeRemaining;
    int abilityId;
    char timerBuf[512];

    if (SelectedRow == -1) return;

    abilityId = Abilities[SelectedTab][SelectedRow][0];

    if (((EQPlayer*)(g_pCharInfo)->SpawnInfo)->ActorInfo->AltAdvAbilities[abilityId] > 0) {
        timeRemaining = 0;
        if (HotButton) HotButton->IsEnabled = 1;
        g_pAltAdvManager->IsAbilityReady(g_pCharInfo, &abilityId, &timeRemaining); // 0x004b755b

        if (Timer == 0) return;

        if (timeRemaining <= 0) {
            Timer->SetWindowTextA(g_pStringTable->getString(STR_READY, 0)); // 0x007f9490; 0x00550efe
        } else {
            sprintf(timerBuf, "%02d:%02d:%02d",   // 0x005fb380
                    timeRemaining / 3600,
                    (timeRemaining / 60) % 60,
                    timeRemaining % 60);
            Timer->SetWindowTextA(timerBuf);
        }
    } else {
        CXWnd** ppw = &Timer;
        if (*ppw == 0) return;
        (*ppw)->SetWindowTextA(g_0x0062ffe0);
    }
}

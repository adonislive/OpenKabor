#include "EQPlayer.h"
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy

// 0x0050b52b EQPlayer_GetConscious
#include "CEverQuest.h"

#include "StringTable.h"

#include "CDisplay.h"
#include "EQ_PC.h"
void EQPlayer::GetConscious()   // 0x0050b52b
{
    if ((int)this == (int)g_pSelf) {
        if (CharInfo == 0) {
            EQTRACE((int)"****** CANNOT FIND EQ_PC FOR %s TO APPLY GETCONSCIOUS\n",(int)Name);   // 0x00402314; 0x00610298
            return;
        }
        unsigned char* ptr = &CharInfo->StunnedState;
        if (*(signed char *)ptr < 3)
            return;
        *ptr &= 0;
        g_pEverQuest->refreshVial(); // 0x0052afb0
        g_pDisplay->SwitchToDefaultCameraMode(); // 0x004aca74
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_ARE_CONSCIOUS_AGAIN, 0)), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    }
    StandingState = 0x69;
    ChangeStance(0x64); // 0x0050be3c
}

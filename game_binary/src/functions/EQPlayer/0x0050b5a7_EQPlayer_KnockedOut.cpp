#include "EQMisc.h"   // passed_solo, passed_tutorial, g_IsTrader
#include "EQPlayer.h"
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy

// 0x0050b5a7 EQPlayer_KnockedOut
#include "CEverQuest.h"


#include "StringTable.h"
#include "EQ_PC.h"


void EQPlayer::KnockedOut()   // 0x0050b5a7
{
    if (*(char *)&passed_solo == 0 && passed_tutorial == 0) {
        ChangeStance(0x73); // 0x0050be3c
        if ((int)this == (int)g_pSelf) {
            char *charInfo = (char *)CharInfo;
            if (!charInfo) {
                EQTRACE((int)"****** CANNOT FIND EQ_PC FOR %s TO APPLY KNOCKED OUT\n",(int)Name);   // 0x00402314; 0x006102d0
                return;
            }
            unsigned char* ptr = &((EQ_PC*)charInfo)->StunnedState;
            if (*(signed char *)ptr > 0) return;
            *ptr = 3;
            g_pEverQuest->refreshVial(); // 0x0052afb0
            camera_view = 1;   // 0x0063be68
            g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_YOU_HAVE_BEEN_KNOCKED_UNCONSCIOUS, 0)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        }
    }
    MovementSpeedHeading = 0.0f;
    MovementSpeedPitch = 0.0f;
    MovementSpeed = 0.0f;
}

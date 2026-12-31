// 0x0051f72c EQPlayer_InitSneakMod
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPMInfo.h"
#pragma optimize("y", off)
void EQPlayer::InitSneakMod()   // 0x0051f72c
{
    if (ActorInfo == 0) {
        EQTRACE((int)"ERROR: LocalInfo is NULL in InitSneakMod, can't properly set sneakmod.\n");   // 0x00402314; 0x00610374
        return;
    }
    ActorInfo->SneakModifier = 0.5f;
    if (Class == CLASS_ROGUE && Level > 50) {
        float levelBonus = (float)(int)(Level - 50);
        if (levelBonus > 10.0f) {
            levelBonus = 10.0f;
        }
        ActorInfo->SneakModifier += levelBonus * 0.1f;
    }
}
#pragma optimize("y", on)

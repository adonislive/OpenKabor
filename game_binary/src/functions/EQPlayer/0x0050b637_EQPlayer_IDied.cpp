#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "Packets.h"   // Death_Struct, message 0x404A
#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x0060fcf8; // KILLER_NPC
// 0x0050b637 EQPlayer_IDied

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
#include "EQMisc.h"   // EqGetTime 0x004f35e0
int __cdecl MakeNPCCorpseName(char* nameBuffer, unsigned short id);   // definer's C++ declaration; 0x004ef4be





#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x0050b637
void EQPlayer::IDied(Death_Struct* death)   // 0x0050b637; message 0x404A
{
    if (Type >= 2)
        return;

    if ((int)this == (int)g_pSelf) {
        fdebug((const char*)((int)"I died.\n"));   // 0x00564b10; 0x00610318
        unsigned short killerSpawnId = death->killer_id;
        EQPlayer* killerEntity;
        if (killerSpawnId <= 0 || killerSpawnId >= 0x1388) {
            killerEntity = 0;
        } else {
            killerEntity = g_EntityArray[(unsigned int)killerSpawnId];
        }
        if (killerEntity == 0) {
            g_0x0060fcf8 = 1;
        } else {
            g_0x0060fcf8 = (unsigned int)(killerEntity)->Type;
        }
        ActorInfo->DeathTimer = 0;
    } else {
        int currentTime = EqGetTime();
        ActorInfo->DeathTimer = currentTime;
    }

    KnockedOut(); // 0x0050b5a7

    if (Type == 0 && Deity != DEITY_MNPC) {
        unsigned short corpseNum = death->corpseid;
        sprintf(Name, "%s's corpse%u", Name, corpseNum);  // 0x005c5f6c; 0x00610308
    } else {
        unsigned short corpseNum = death->corpseid;
        MakeNPCCorpseName(Name, corpseNum);   // 0x004ef4be
    }

    Type = 2;
    VisibilityState = 0;
    g_pDisplay->UpdatePlayerVisibility(this); // 0x004af894
    StandingState = 0x78;
    SetCurrentLoopSound(0); // 0x0051f668

    if ((int)this == (int)g_pSelf) {
        g_pEqSoundManager->SetMusicSelection(8, 1); // 0x004d54c1
    }

    LevitationState = 0;
    MovementSpeedHeading = 0.0f;
    MovementSpeedPitch = 0.0f;
    MovementSpeed = 0.0f;
    MovementSpeedY = 0.0f;
    MovementSpeedX = 0.0f;
    MovementSpeedZ = 0.0f;
    ActorInfo->IsAffectedByGravity = 1;

    if ((int)this == (int)g_pSelf) {
        ActorInfo->Unknown300 = 1;
    }
}

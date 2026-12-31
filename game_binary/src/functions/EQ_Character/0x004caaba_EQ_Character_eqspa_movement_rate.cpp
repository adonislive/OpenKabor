extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern "C" const float g_0x005e577c;   // 0.01f at 0x005e577c (data placement: eqgame reads this one; the literal is 0x005e6200)
// 0x004caaba EQ_Character_eqspa_movement_rate  __thiscall(short movementModifier)
// this=ESI (/Os), RET 4. SpawnInfo at this+0xd74, playerData at SpawnInfo+0x84.

#include <stdlib.h>  // abs (the real C runtime header)
#include "EQMisc.h"   // g_RunMode
#include "EQPlayer.h"


#include "EQ_Character.h"
#include "EQPMInfo.h"

void EQ_Character::eqspa_movement_rate(short movementModifier)
{
    int actorInfo;
    if (SpawnInfo != 0 &&
        (actorInfo = (int)SpawnInfo->ActorInfo, actorInfo != 0) &&
        ((int)((EQPMInfo*)actorInfo)->Mount == 0 || movementModifier <= 0)) {
        if (movementModifier <= -1000) {
            ((EQPMInfo*)actorInfo)->MovementSpeedModifier = (float)(int)movementModifier;
            SpawnInfo->MovementSpeed = 0.0f;
            SpawnInfo->MovementSpeedY = 0.0f;
            SpawnInfo->MovementSpeedX = 0.0f;
            SpawnInfo->MovementSpeedHeading = 0.0f;
            SpawnInfo->TurnOffAutoFollow(); // 0x00507e0a
        }
        else {
            if (movementModifier < -0x41)
                movementModifier = -0x41;
            int playerData = abs((int)movementModifier);  // 0x005c7180
            float scaled = (float)playerData * g_0x005e577c;
            SpawnInfo->ActorInfo->MovementSpeedModifier =
                scaled * SpawnInfo->RunSpeed;
            if (movementModifier < 0) {
                float *p = &SpawnInfo->ActorInfo->MovementSpeedModifier;
                *p = -*p;
            }
            if (g_RunMode != 0) {   // 0x0079856d
                int ability = GetAbility(0xd);
                if (movementModifier == 0 && ability != 0) {
                    if (ability == 1)
                        SpawnInfo->ActorInfo->MovementSpeedModifier = 0.08f;
                    else if (ability == 2)
                        SpawnInfo->ActorInfo->MovementSpeedModifier = 0.14f;
                    else if (ability == 3)
                        SpawnInfo->ActorInfo->MovementSpeedModifier = 0.21f;
                }
            }
        }
    }
}

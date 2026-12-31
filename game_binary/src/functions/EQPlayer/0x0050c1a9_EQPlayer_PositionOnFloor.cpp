
// 0x0050c1a9 EQPlayer_PositionOnFloor
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "CDisplay.h"
void EQPlayer::PositionOnFloor()   // 0x0050c1a9
{
    float height = ((g_pDisplay)->*(float (CDisplay::*)(void*, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(this, Y, X, Z, 1);   // 0x004b3a84 (definer declared int, int, float, float, char)
    if (height != (-1.0e+27f)) {   // 0x005e76f4
        ActorInfo->FloorZ = height;
        Z = height + ModelHeightOffset;
    }
    g_pDisplay->UpdatePlayerActor(this);   // 0x004af76e
}

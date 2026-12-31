#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names

// 0x0051ff5f EQPlayer_Dismount

#include "CDisplay.h"
#include "EQPMInfo.h"
void EQPlayer::Dismount()   // 0x0051ff5f
{
    int dagLeftPoint = 0;
    EQPMInfo* actor = ActorInfo;
    if (!actor)
        return;
    EQPlayer *mount = actor->Mount;   // the actor's mount
    if (!mount)
        return;
    if (mount->Race != RACE_HORSE) {
        dagLeftPoint = (int)mount->ActorInfo->DagRightPoint;
    }
    g_pDisplay->AttachPlayerToPlayerDag(this, mount, dagLeftPoint); // 0x004b079f

    mount = ActorInfo->Mount;
    if (mount->Race == RACE_HORSE) {
        mount->MovementSpeed = 0.0f;
        mount = ActorInfo->Mount;
        mount->MovementSpeedHeading = 0.0f;
        if ((int)this == (int)g_pSelf)
            g_pControlledPlayer = g_pSelf;
        SetHeights(); // 0x0051f79b
    }

    mount = ActorInfo->Mount;
    mount->ActorInfo->Rider = 0;
    ActorInfo->Mount = 0;
    ViewActorPitch = 0.0f;
    g_pDisplay->UpdatePlayerVisibility(this); // 0x004af894
}

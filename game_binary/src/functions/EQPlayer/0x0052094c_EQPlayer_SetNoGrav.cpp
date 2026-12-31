// 0x0052094c EQPlayer_SetNoGrav
#include "EQPlayer.h"
#include "EQPMInfo.h"
void EQPlayer::SetNoGrav(short value)   // 0x0052094c
{
    if (!ActorInfo)
        return;
    LevitationState = value;
    if (value == 0)
        ActorInfo->IsAffectedByGravity = 1;
    else
        ActorInfo->IsAffectedByGravity = 0;
    if (LevitationState == 2)
        ActorInfo->LevitationMovementCounter = 1;
    else
        ActorInfo->LevitationMovementCounter = (short)0xffff;
}

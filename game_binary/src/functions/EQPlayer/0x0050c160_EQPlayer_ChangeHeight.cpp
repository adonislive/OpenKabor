
// 0x0050c160 EQPlayer_ChangeHeight
#include "EQPlayer.h"
#include "CDisplay.h"
#include "EQPMInfo.h"
void EQPlayer::ChangeHeight(float desiredHeight)   // 0x0050c160
{
    EQPlayer *entity = this;
    do {
        entity->Height = desiredHeight;
        entity->SetHeights(); // 0x0051f79b
        g_pDisplay->SetActorScaleFactor((int)entity->ActorInfo->ActorInstance, entity->ActorInfo->ScaleFactor, 1); // 0x004aa6ac
        entity = entity->ActorInfo->Mount;
    } while (entity);
}

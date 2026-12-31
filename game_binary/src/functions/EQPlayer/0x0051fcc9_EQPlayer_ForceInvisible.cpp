
// 0x0051fcc9 EQPlayer_ForceInvisible
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // _imp__t3dSetActorInvisible
void EQPlayer::ForceInvisible(bool isInvisible)   // 0x0051fcc9
{
    if (ActorInfo)
        _imp__t3dSetActorInvisible((int)ActorInfo->ActorInstance, isInvisible);  // 0x007f9ac0
}

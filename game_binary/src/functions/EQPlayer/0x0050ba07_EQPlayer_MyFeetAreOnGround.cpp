// g_0x005e3c94: read as 0.001f (data placement: the literal sits at 0x005e3c94)

// 0x0050ba07 EQPlayer_MyFeetAreOnGround
#include "EQPlayer.h"
#include "EQPMInfo.h"
bool EQPlayer::MyFeetAreOnGround()   // 0x0050ba07
{
    float actorZ = ActorInfo->FloorZ + 0.5f;   // was + g_0x005e60ec below (the literal kept first)
    if (Z - ModelHeightOffset + MovementSpeedZ > actorZ + (0.001f))
        return 0;
    return 1;
}

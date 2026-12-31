// 0x0050c1fe EQPlayer_IsRoleplaying
#include "EQPlayer.h"
bool EQPlayer::IsRoleplaying()   // 0x0050c1fe
{
    if (AnonymousState > 1)
        return 1;
    return 0;
}

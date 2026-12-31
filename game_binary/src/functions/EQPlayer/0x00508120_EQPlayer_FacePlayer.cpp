
// 0x00508120 EQPlayer_FacePlayer
#include "EQPlayer.h"
#include "EQMisc.h"   // get_bearing 0x004f3777
void EQPlayer::FacePlayer(EQPlayer* target)   // 0x00508120
{
    Heading = get_bearing(Y, X, target->Y, target->X);
}

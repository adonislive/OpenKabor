// 0x0050bc30 EQPlayer_feetEnvironmentChange

#include "EQPlayer.h"
#include "EQPMInfo.h"

void EQPlayer::feetEnvironmentChange(unsigned char newEnv)   // 0x0050bc30
{
    unsigned char *feetPtr = &ActorInfo->FeetEnvironment;
    unsigned char oldEnv = *feetPtr;
    if (oldEnv == newEnv)
        return;
    short soundId = -1;
    *feetPtr = newEnv;
    if (oldEnv > 0 && newEnv == 0)
        soundId = 99;
    if (newEnv == 5 || newEnv == 6)
        goto speed_check;
    if (newEnv != 7) {
        if (newEnv == 8)
            goto speed_check;
        if (newEnv <= 8)
            goto check_soundId;
        if (newEnv <= 10)
            goto speed_check;
        goto check_soundId;
    }
    soundId = 99;
    goto play;
speed_check:
    if (MovementSpeedZ >= 1.0f || MovementSpeedZ <= (-1.0f))   // 0x005e7378, 0x005e780c
        soundId = 100;
check_soundId:
    if (soundId == -1)
        return;
play:
    PlaySoundA((int)soundId); // 0x0050c23e
}

#include "EQPlayer.h"

// 0x0051f668 EQPlayer_SetCurrentLoopSound
#include "EqMobileEmitter.h"
#include "EQPMInfo.h"
void EQPlayer::SetCurrentLoopSound(int soundId)   // 0x0051f668
{
    if (soundId == 0)
        soundId = ActorInfo->Sounds[0];
    if (Type >= 2)
        soundId = 0;
    if ((int)this == (int)g_pSelf)
        soundId = 0;
    ActorInfo->CurrentLoopSound = soundId;
    EqMobileEmitter* emitter = ActorInfo->MobileEmitter;
    if (emitter) {
        int finalSound = ActorInfo->CurrentLoopSound;
        if (finalSound == 0) {
            emitter->SetWave(finalSound, Name); // 0x004d6793
        } else {
            emitter->SetWave(finalSound + 3000, Name); // 0x004d6793
        }
    }
}

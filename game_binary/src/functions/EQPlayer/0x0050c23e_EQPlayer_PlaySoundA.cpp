#include "EqSoundManager.h"
#include "EQPlayer.h"
// 0x0050c23e EQPlayer_PlaySoundA

#include "EQPMInfo.h"
struct SoundControl {
    float volume;
    int field_04;
    int field_08;
    int field_0c;
    float x;
    float y;
    float z;
    float halfHeight;
    float radius;
    int field_24;
    int isLocal;
    SoundControl();   // 0x0054fb46
};
#pragma optimize("y", off)
void EQPlayer::PlaySoundA(int soundId)   // 0x0050c23e
{
    bool isLocal;
    if ((int)this == (int)g_pSelf || (int)ActorInfo->Rider == (int)g_pSelf) {
        isLocal = true;
    } else {
        isLocal = false;
    }
    SoundControl sc;
    sc.x = Y;   // +0x48 (the position's first float goes to the sound's first)
    float halfHeight = Height * 0.5f;
    sc.y = X;
    sc.z = Z;
    sc.halfHeight = halfHeight;
    sc.radius = halfHeight * 24.0f;
    sc.isLocal = isLocal ? 1 : 0;
    if (isLocal) {
        sc.volume *= 0.8f;
    }
    g_pEqSoundManager->WavePlay(soundId, &sc); // 0x004d518b
}
#pragma optimize("y", on)

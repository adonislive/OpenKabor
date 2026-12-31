// 0x0054fc48 SoundEmitter::Init (PPC, MMOBUGS; our earlier name InitializeSoundEmitter)

extern "C" void* memset(void*, int, unsigned int);

#include "SoundEmitter.h"
void SoundEmitter::Init()   // 0x0054fc48
{
    memset(&RequiredEnvState, 0, 0x10);   // on purpose one memset for RequiredEnvState, RequiredTimeOfDay, Unknown50, Unknown54 (+0x48..+0x57), as the original clears them

    Volume = 1.0f;
    MusicId = 0;
    LastPlayTime = 0;
    EffectsLevel = 1.0f;

    Delay = 0;
    Asset = 0;
    Unknown10 = 0.0f;

    LoopingInstance = 0;
    Name[0] = 0;
    Unknown14 = 0.0f;

    Next = 0;
    MusicMgr = 0;
    X = 0.0f;

    PoolNumber = 0;
    LoopCount = 1;
    Y = 0.0f;

    MinDelay = 1000;
    MaxDelay = 1000;
    Z = 0.0f;

    FadeInTime = 0;
    FadeOutTime = 0;
    MinDistance = 0.0f;

    Enabled = 1;
    MaxDistance = 0.0f;

    Radius = 0.0f;
    Scatter = 0.0f;
}

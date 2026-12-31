// 0x004d4ebf EqSoundManager::LoadGlobalEmitters
#include "EqSoundManager.h"
#include "SoundEmitter.h"
#include "EmitterManager.h"
void EqSoundManager::LoadGlobalEmitters()   // 0x004d4ebf
{
    int zero = 0;
    if (Disabled)
        return;
    RainEmitter = new SoundEmitter(EmitterMgr, WaveGet(0x9F), zero);   // 0x0054fb7d; 0x004d5245 (wave slot 0x9F, rainloop)
    RainEmitter->MinDelay = zero;
    RainEmitter->MaxDelay = zero;
    RainEmitter->LoopCount = zero;
    RainEmitter->Radius = 0.0f;
    RainEmitter->MinDistance = 0.0f;
    RainEmitter->MaxDistance = 0.0f;
    RainEmitter->FadeInTime = 0x7D0;
    RainEmitter->FadeOutTime = 0xBB8;
    RainEmitter->Volume = 0.5f;
    RainEmitter->Enable(zero); // 0x00550083
    EmitterMgr->Add(RainEmitter); // 0x005508dc
    WindEmitter = new SoundEmitter(EmitterMgr, WaveGet(0x9E), zero);   // 0x0054fb7d; 0x004d5245 (wave slot 0x9E, wind_lp1)
    WindEmitter->MinDelay = zero;
    WindEmitter->MaxDelay = zero;
    WindEmitter->LoopCount = zero;
    WindEmitter->Radius = 0.0f;
    WindEmitter->MinDistance = 0.0f;
    WindEmitter->MaxDistance = 0.0f;
    WindEmitter->FadeInTime = 0x7D0;
    WindEmitter->FadeOutTime = 0xBB8;
    WindEmitter->Volume = 0.5f;
    WindEmitter->Enable(zero); // 0x00550083
    EmitterMgr->Add(WindEmitter); // 0x005508dc
}

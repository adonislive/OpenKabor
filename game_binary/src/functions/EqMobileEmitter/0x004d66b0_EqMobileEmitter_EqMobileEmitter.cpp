#include "EmitterManager.h"
#include "EqSoundManager.h"
#include "SoundEmitter.h"
#include "EqMobileEmitter.h"
// 0x004d66b0 EqMobileEmitter_EqMobileEmitter
// MMOBUGS's list (EQClasses.cpp:4678), Mac (__ZN15EqMobileEmitterC1EP14EqSoundManager) and PPC name it, the same signature; the
// file name had a double underscore.
EqMobileEmitter::EqMobileEmitter(EqSoundManager* soundMgr)   // 0x004d66b0
{
    SoundMgr = soundMgr;
    if (!soundMgr->Disabled) {
        Emitter = new SoundEmitter(SoundMgr->EmitterMgr, (SoundAsset*)0, 0);   // 0x0054fb7d
        Emitter->MinDelay = 0;
        Emitter->MaxDelay = 0;
        Emitter->LoopCount = 0;
        Emitter->MinDistance = 3.0f;
        Emitter->MaxDistance = Emitter->MinDistance * 24.0f;
        Emitter->Radius = Emitter->MaxDistance;
        SoundMgr->EmitterMgr->Add(Emitter); // 0x005508dc
    }
}

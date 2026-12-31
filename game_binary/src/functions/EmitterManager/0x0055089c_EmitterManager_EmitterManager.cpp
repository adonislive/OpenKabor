// 0x0055089c EmitterManager::EmitterManager
#include "EmitterManager.h"
// 0x0055089c
EmitterManager::EmitterManager(SoundManager* soundMgr) {   // 0x0055089c (EqSoundManager's ctor news it)
    Count = 0;
    Head = 0;
    SoundMgr = soundMgr;
    EffectsLevel = 1.0f;
    VolumeLevel = 1.0f;
}

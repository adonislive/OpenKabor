// EmitterManager.h -- shared class header.
// No base; 0x14 bytes (EqSoundManager's ctor news it). Fields from our code. Members: the definers'
// names and types; GetEffectsLevel 0x00550949, GetVolumeLevel 0x0055094d and GetListenerLocation 0x0055095b were labelled on SoundEmitter / SoundObject
// until (they run on this class).
#ifndef EMITTERMANAGER_H
#define EMITTERMANAGER_H

#include "CXStr.h"
#include "CXRect.h"

class SoundManager; class SoundEmitter;

class EmitterManager {
public:
    EmitterManager(SoundManager*);                                            // 0x0055089c
    void SetVolumeLevel(float);                                               // 0x0054f00f (folded with AudioObject::SetPoolNumber: the same 4-byte store)
    ~EmitterManager();                                                        // 0x005508b9
    void Add(SoundEmitter*);                                                  // 0x005508dc
    void Remove(SoundEmitter*);                                               // 0x005508fb
    void GiveTime();                                                          // 0x00550930
    void SetEffectsLevel(float);                                              // 0x00550951
    float GetEffectsLevel();                                                  // 0x00550949
    float GetVolumeLevel();                                                   // 0x0055094d (VolumeLevel)
    void GetListenerLocation(float*, float*, float*, float*);                 // 0x0055095b

    SoundManager* SoundMgr;             // +0x00  the ctor's argument; the listener's location comes from it
    SoundEmitter* Head;                 // +0x04  the emitter list (SoundEmitter::Next)
    int Count;                          // +0x08  Add / Remove
    float EffectsLevel;                 // +0x0C  EqSoundManager::SetEffectsLevel's value; 1.0 at first
    float VolumeLevel;                  // +0x10  EqSoundManager::SetWaveVolume 0x004d60a9's value (its SoundVolume); 1.0 at first
};                                      // 0x14 bytes

#endif // EMITTERMANAGER_H

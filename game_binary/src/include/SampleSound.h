// SampleSound.h -- shared class header. The 2D wave sample: vtable 0x005e8e24 (its ctor 0x0054f033 and
// dtor 0x0054f09f store it); base AudioObject (the ctor calls AudioObject(int) 0x0054efc2, the dtor ~AudioObject 0x0054f004).
// Name: the callgraph label of its member 0x0054f0bf (SampleSound_SetSampleVolume) and its definers' stand-in; the Mac
// binary calls the class WaveInstance (a rename waits until later). A flat wave: 0x30 bytes (SoundManager::AddPool 0x0054e98c news it). Fields from
// our code.
#ifndef SAMPLESOUND_H
#define SAMPLESOUND_H

#include "AudioObject.h"

class SampleSound : public AudioObject {   // vtable 0x005e8e24
public:
    SampleSound(SoundManager*);                                               // 0x0054f033
    virtual ~SampleSound();                                                   // 0x0054f09f (scalar deleting dtor 0x0054f083; vtable slot 0)
    // AudioObject's slots 3-8 (the Mac binary's names)
    virtual bool GiveTime();                   // 0x0054f170 slot 3
    virtual void Play(SoundControl*);          // 0x0054f20f slot 4
    virtual void AdjustVolume(float, int);     // 0x0054f0bf slot 5
    virtual InstanceType GetType();            // 0x00413b14 (folded: return 0) slot 6
    virtual void Move(float, float, float);    // 0x0054f16d (folded: ret 0Ch) slot 7
    virtual void GuaranteeStopped();           // 0x0054f119 slot 8

    int Handle;                         // +0x18  AIL_allocate_sample_handle (a Miles handle); the dtor releases it
    float TargetVolume;                 // +0x1C  AdjustVolume stores the wanted volume; GiveTime moves CurrentVolume toward it
    float CurrentVolume;                // +0x20  the volume given to Miles
    float StartVolume;                  // +0x24  AdjustVolume copies CurrentVolume here: where the fade starts
    int StartTime;                      // +0x28  GetTickCount when the fade started
    int FadeTime;                       // +0x2C  the fade's length in ms (AdjustVolume's second argument)
};                                      // 0x30 bytes

#endif // SAMPLESOUND_H

// Audio3DSample.h -- shared class header.
// A positioned wave (Mac Wave3dInstance): 0x30 bytes (SoundManager::AddPool 0x0054e98c news it), the same six fields as SampleSound. Fields from
// our code.
#ifndef AUDIO3DSAMPLE_H
#define AUDIO3DSAMPLE_H

#include "AudioObject.h"   // the base
#include "CXStr.h"
#include "CXRect.h"

class Audio3DSample : public AudioObject {   // vtable 0x005e8e48
public:
    Audio3DSample(SoundManager*);                                             // 0x0054f290 (calls AudioObject 0x0054efc2)
    virtual ~Audio3DSample();                                                 // 0x0054f2fc (scalar deleting dtor 0x0054f2e0; vtable slot 0)
    // AudioObject's slots 3-8 (the Mac binary's names)
    virtual bool GiveTime();                   // 0x0054f367 slot 3
    virtual void Play(SoundControl*);          // 0x0054f44b slot 4
    virtual void AdjustVolume(float, int);     // 0x0054f3f5 slot 5
    virtual InstanceType GetType();            // 0x0054f548 slot 6
    virtual void Move(float, float, float);    // 0x0054f51f slot 7
    virtual void GuaranteeStopped();           // 0x0054f31c slot 8

    int Handle;                         // +0x18  AIL_allocate_3D_sample_handle (a Miles handle); the dtor releases it
    float TargetVolume;                 // +0x1C  AdjustVolume stores the wanted volume; GiveTime moves CurrentVolume toward it
    float CurrentVolume;                // +0x20  the volume given to Miles
    float StartVolume;                  // +0x24  AdjustVolume copies CurrentVolume here: where the fade starts
    int StartTime;                      // +0x28  GetTickCount when the fade started
    int FadeTime;                       // +0x2C  the fade's length in ms (AdjustVolume's second argument)
};                                      // 0x30 bytes

#endif // AUDIO3DSAMPLE_H

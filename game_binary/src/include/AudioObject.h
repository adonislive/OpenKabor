// AudioObject.h -- shared class header.
// One playing sound (Mac SoundInstance), the abstract base of SampleSound, Audio3DSample and MidiHandler. SoundManager
// makes them up front and keeps them in pools; SoundAsset::Play borrows one and links it on the asset's Instances.
// 0x18 bytes (the subclasses' fields start at +0x18). Fields from our code.
#ifndef AUDIOOBJECT_H
#define AUDIOOBJECT_H

#include "SoundObject.h"   // the base
#include "CXStr.h"
#include "CXRect.h"

class SoundAsset;     // SoundAsset.h: the SetSoundAsset parameter
class SoundManager;
struct SoundControl;  // Mac's SoundControl: the Play parameter (each Play definer's file has its view of the fields)
enum InstanceType {}; // an instance's kind, the slot 6 GetType's result: 0 SampleSound (0x00413b14), 1 Audio3DSample (0x0054f548), 2 MidiHandler (0x0054f753); also a sample pool's kind
                      // (Mac, MMOBUGS name the type; no source names its values)

class AudioObject : public SoundObject {   // vtable 0x005e8e00 (slots 3-8 __purecall: an abstract base)
public:
    AudioObject(SoundManager*);                                               // 0x0054efc2 (calls SoundObject() 0x0054ef7f; the manager making it)
    virtual ~AudioObject();                                                   // 0x0054f004 (scalar deleting dtor 0x0054efe8; vtable slot 0)
    // 0x0054f033 is SampleSound's ctor -- it stores SampleSound's vtable 0x005e8e24
    // The vtable slots 1-8 (names: the Mac binary's SoundInstance). 0x0054f31c is
    // Audio3DSample::GuaranteeStopped.
    virtual void SetSoundAsset(SoundAsset*);       // 0x0054f019 slot 1
    virtual void SetPoolNumber(int);               // 0x0054f00f slot 2
    virtual bool GiveTime() = 0;                   // slot 3 (__purecall: an abstract base)
    virtual void Play(SoundControl*) = 0;          // slot 4
    virtual void AdjustVolume(float, int) = 0;     // slot 5
    virtual InstanceType GetType() = 0;            // slot 6
    virtual void Move(float, float, float) = 0;    // slot 7
    virtual void GuaranteeStopped() = 0;           // slot 8

    SoundManager* Manager;              // +0x08  the ctor's (0x0054efc2) argument (SoundManager::AddPool 0x0054e98c passes its SoundManager); 0 once the manager is gone
    SoundAsset* Asset;                  // +0x0C  SetSoundAsset stores it; each Play gives its Buffer to Miles
    int PoolNumber;                     // +0x10  SetPoolNumber 0x0054f00f stores it; SoundManager::ReturnInstance 0x0054ec05 returns the instance to that pool
    AudioObject* Next;                  // +0x14  the link in a pool, or in SoundAsset::Instances
};                                      // 0x18 bytes

#endif // AUDIOOBJECT_H

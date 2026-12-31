// SoundAsset.h -- shared class header.
// One loaded sound file (.wav / .mp3 / .xmi): its bytes, its name and the instances playing it. Base SoundObject;
// `new 0x220` (EqSoundManager::GetAsset); vtable 0x005e8e90. Fields from our code.
#ifndef SOUNDASSET_H
#define SOUNDASSET_H

#include "SoundObject.h"   // the base: the ctor 0x0054f757 calls SoundObject() 0x0054ef7f, the dtor 0x0054f8c0 ~SoundObject 0x0054efab
#include "CXStr.h"
#include "CXRect.h"

class SoundManager; class AudioObject; struct SoundControl;
enum AssetType {};   // the asset's Type, GetType's (0x0054f95c) result (MMOBUGS names the type; no source names its values)

class SoundAsset : public SoundObject {   // vtable 0x005e8e90
public:
    SoundAsset(SoundManager*, char*, char*, int);         // 0x0054f757
    virtual ~SoundAsset();                            // 0x0054f8c0 (scalar deleting dtor 0x0054f8a4, compiler_generated.txt; vtable slot 0)
    AssetType GetType();                                                      // 0x0054f95c
    bool IsPlaying();                                                         // 0x0054f9f0 (Instances != 0)
    void AdjustVolume(float, int);                                            // 0x0054f9fc
    char* GetName();                                                          // 0x0054fa23
    AudioObject* Play(SoundControl*);                                         // 0x0054fa27 (Mac, PPC, MMOBUGS SoundInstance* Play(SoundControl*); returns the instance or 0)
    void Stop();                                                              // 0x0054fb38
    void GiveTime();                                                          // 0x0054f989 (steps the playing instances, returns the finished ones; PPC, MMOBUGS)
    void YourManagerDeleted();                                                // 0x0054f963 (~SoundManager calls it: detaches the instances, clears Manager)

    char Name[0x200];                   // +0x008  the file name (GetName 0x0054fa23; SoundManager::AssetGet 0x0054eccb compares it)
    void* Buffer;                       // +0x208  the file's bytes (the instances pass them to Miles; the dtor deletes them)
    int BufferSize;                     // +0x20C
    int Type;                           // +0x210  from the extension: 1 .wav, 2 .mp3, 3 .xmi, 0 anything else
    SoundManager* Manager;              // +0x214  the ctor's first argument; 0 once the manager is gone
    AudioObject* Instances;             // +0x218  the instances playing it now (linked at AudioObject +0x14)
    SoundAsset* Next;                   // +0x21C  SoundManager's AssetList
};                                                                // 0x220 bytes

#endif // SOUNDASSET_H

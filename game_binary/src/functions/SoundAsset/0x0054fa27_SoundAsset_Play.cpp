// 0x0054fa27 SoundAsset::Play

#include "SoundAsset.h"
#include "SoundManager.h"
#include "AudioObject.h"

// Mac's SoundControl as Play reads it; on purpose here: AudioObject.h only declares it
struct SoundControl {
    float Volume;          // 0x00
    int FadeTime;          // 0x04
    int LoopCount;         // 0x08
    int SequenceNumber;    // 0x0c
    float PosX;            // 0x10
    float PosY;            // 0x14
    float PosZ;            // 0x18
    float MinDistance;     // 0x1c
    float MaxDistance;     // 0x20
    float EffectsLevel;    // 0x24
    int PoolNumber;        // 0x28
};

// 0x0054fa27
AudioObject* SoundAsset::Play(SoundControl* control)   // 0x0054fa27 (returns the instance or 0)
{
    float lx;
    float ly;
    float lz;

    if (Manager == 0)
        return 0;
    if (control != 0 && control->Volume <= 0.0)
        return 0;
    int type = Type;
    if (type <= 0)
        return 0;

    AudioObject* instance;
    if (type > 2) {
        if (type != 3)
            return 0;
        instance = Manager->BorrowInstance((InstanceType)2, control->PoolNumber);   // 0x0054ebb8 (2: the MIDI instance)
    } else if (control == 0 || (control->MinDistance == 0.0f && control->MaxDistance == 0.0f) || type == 2) {
        instance = Manager->BorrowInstance((InstanceType)0, control->PoolNumber);   // 0x0054ebb8 (0: flat)
    } else {
        Manager->GetListenerLocation(&lx, &ly, &lz, 0); // 0x0054eb82
        if ((lx - control->PosX) * (lx - control->PosX) +
            (ly - control->PosY) * (ly - control->PosY) +
            (lz - control->PosZ) * (lz - control->PosZ) >= control->MaxDistance * control->MaxDistance)
            return 0;
        instance = Manager->BorrowInstance((InstanceType)1, control->PoolNumber);   // 0x0054ebb8 (1: 3D)
    }

    if (instance != 0) {
        AudioObject** p = &Instances;
        instance->Next = *p;
        *p = instance;
        instance->SetSoundAsset(this);   // AudioObject slot 1
        instance->Play(control);            // AudioObject slot 4
        return instance;
    }
    return 0;
}

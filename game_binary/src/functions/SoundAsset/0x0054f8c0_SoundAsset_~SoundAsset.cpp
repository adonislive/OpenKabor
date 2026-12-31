#include "SoundManager.h"
#include "SoundObject.h"
#include "AudioObject.h"
// Source shape: throw() on the base dtors marks them nothrow


#include "SoundAsset.h"   // on the header class (was a local SoundAsset : AudioObj_SA : BaseObj_SA -- the base dtor call stood for ~SoundObject 0x0054efab)


// 0x0054f8c0 SoundAsset::~SoundAsset
SoundAsset::~SoundAsset() {
    if (Manager) {
        Manager->AssetRemove(this); // 0x0054ec89
    }
    AudioObject* obj = Instances;
    while (obj) {
        AudioObject* next = obj->Next;
        obj->AdjustVolume(0.0f, 0);   // AudioObject slot 5
        obj->SetSoundAsset(0);        // AudioObject slot 1
        obj->Next = 0;
        if (Manager) {
            Manager->ReturnInstance(obj); // 0x0054ec05
        }
        obj->Release(); // 0x0054efb2
        obj = next;
    }
    Instances = 0;
    ::operator delete(Buffer);  // 0x005c63b3
}

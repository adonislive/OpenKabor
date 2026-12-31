// 0x004d518b EqSoundManager_WavePlay (member function)

#include "EqSoundManager.h"
// Mac's SoundControl (the Play parameter; AudioObject.h declares it) as WavePlay uses it. A local view on purpose:
// it runs to +0x38, because the default control's +0x2C..+0x34 hold GetListenerLocation's outputs, while SoundControl
// is 0x2C bytes; its ctor is SoundControl::SoundControl 0x0054fb46.
struct SoundControl {
    float Volume;           // 0x00
    int FadeTime;           // 0x04
    int LoopCount;          // 0x08
    int SequenceNumber;     // 0x0c
    float PosX;             // 0x10
    float PosY;             // 0x14
    float PosZ;             // 0x18
    float MinDistance;      // 0x1c
    float MaxDistance;      // 0x20
    float EffectsLevel;     // 0x24
    int PoolNumber;         // 0x28
    float ListenerAngle;    // 0x2c  GetListenerLocation's fourth output, the listener's angle; not read here
    float ListenerZ;        // 0x30  GetListenerLocation's third output, copied to PosZ
    float ListenerY;        // 0x34  GetListenerLocation's second output, copied to PosY

    SoundControl();     // 0x0054fb46
};

#include "SoundAsset.h"
#include "SoundManager.h"
void EqSoundManager::WavePlay(int slotId, void* ctrl)   // 0x004d518b
{
    if (!Disabled) {
        SoundControl localCtrl;
        SoundControl* p = (SoundControl*)ctrl;
        if (p == 0) {
            p = &localCtrl;
            SoundMgr->GetListenerLocation((float*)&ctrl, &localCtrl.ListenerY, &localCtrl.ListenerZ, &localCtrl.ListenerAngle); // 0x0054eb82
            p->PosX = *(float*)&ctrl;
            p->PosY = localCtrl.ListenerY;
            p->PosZ = localCtrl.ListenerZ;
            p->MinDistance = 1000.0f;
            p->MaxDistance = 10000.0f;
            p->EffectsLevel = 0.0f;
        } else {
            p->EffectsLevel = EffectsLevel * p->EffectsLevel;
            p->PosZ = -p->PosZ;
        }
        p->Volume = SoundVolume * p->Volume;
        SoundAsset* asset = Waves[slotId].Asset;
        if (asset)
            asset->Play(p); // 0x0054fa27
    }
}

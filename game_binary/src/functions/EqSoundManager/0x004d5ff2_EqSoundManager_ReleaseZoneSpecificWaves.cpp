// 0x004d5ff2 EqSoundManager_ReleaseZoneSpecificWaves
// MMOBUGS's list names it (EQClasses.cpp:4606); Mac and PPC have none. Ours was SetCurrentZone2. It frees the waves loaded for
// the zone (ZoneLoaded set). Caller: SetCurrentZone 0x004d5512.
#include "EqSoundManager.h"
#include "SoundObject.h"
#include "SoundAsset.h"
void EqSoundManager::ReleaseZoneSpecificWaves()   // 0x004d5ff2
{
    if(Disabled) return;
    for (int i = 0; i < 0xFA0; i++) {
        if(Waves[i].Asset && Waves[i].ZoneLoaded) {
            Waves[i].Asset->AdjustVolume(0.0f, 0); // 0x0054f9fc
            Waves[i].Asset->Release(); // 0x0054efb2
            Waves[i].Asset = 0;
        }
    }
}

#include <string.h>  // _stricmp (the real C runtime header)
extern "C" {
}

// 0x004d5103 EqSoundManager_WaveLoad
// Mac (__ZN14EqSoundManager8WaveLoadEPcib), PPC (WaveLoad__14EqSoundManagerFPcib) and MMOBUGS's list (EQClasses.cpp:4546) name
// it; ours was WaveLoadSingle (the file name had a double underscore). It loads one wave into a slot.
#include "EqSoundManager.h"
#include "SoundObject.h"
#include "SoundAsset.h"
void EqSoundManager::WaveLoad(char *name, int slot, bool flag)   // 0x004d5103
{
    if (!Disabled) {
        if (Waves[slot].Asset) {
            if (_stricmp(Waves[slot].Asset->GetName(), name) == 0)  // 0x005ca3d0; 0x0054fa23
                return;
            Waves[slot].Asset->AdjustVolume(0.0f, 0); // 0x0054f9fc
            Waves[slot].Asset->Release(); // 0x0054efb2
            Waves[slot].Asset = 0;
        }
        Waves[slot].Asset = GetAsset(name); // 0x004d5ea6
        Waves[slot].ZoneLoaded = flag;
    }
}

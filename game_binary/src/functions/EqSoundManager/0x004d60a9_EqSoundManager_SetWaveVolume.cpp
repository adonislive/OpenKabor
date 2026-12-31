
// 0x004d60a9 EqSoundManager_SetWaveVolume
// MMOBUGS's list (the first of the two, as here), Mac (__ZN14EqSoundManager13SetWaveVolumeEf) and PPC name it; ours was
// SetMusicVolume, swapped with 0x004d60cc's. It sets SoundVolume and the emitters' level (EmitterManager::SetVolumeLevel
// 0x0054f00f): the sound slider (OGP_SoundVolumeSlider, ini SoundVolume).

#include "EqSoundManager.h"
#include "EmitterManager.h"

// 0x004d60a9
void EqSoundManager::SetWaveVolume(float volume)   // 0x004d60a9
{
    if (Disabled == 0) {
        SoundVolume = volume;
        EmitterMgr->SetVolumeLevel(volume);   // 0x0054f00f
    }
}

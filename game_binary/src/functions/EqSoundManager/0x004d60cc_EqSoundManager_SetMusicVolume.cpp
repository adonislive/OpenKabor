// 0x004d60cc EqSoundManager_SetMusicVolume
// MMOBUGS's list (the second of the two), Mac (__ZN14EqSoundManager14SetMusicVolumeEf) and PPC name it; ours was SetWaveVolume,
// swapped with 0x004d60a9's. It sets the music volume through MusicManager::SetVolumeLevel 0x00550a91: the music slider
// (OGP_MusicVolumeSlider, ini MusicVolume).
#include "EqSoundManager.h"
#include "MusicManager.h"
// 0x004d60cc
void EqSoundManager::SetMusicVolume(float volume)   // 0x004d60cc
{
    if (Disabled) return;
    MusicMgr->SetVolumeLevel(volume); // 0x00550a91
}

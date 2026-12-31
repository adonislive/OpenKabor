// 0x00550a91 MusicManager::SetVolumeLevel (Mac, PPC, MMOBUGS; our earlier name SetDigitalVolume): the music slider, through
// EqSoundManager::SetMusicVolume 0x004d60cc
#include "MusicManager.h"
#include "MusicTrack.h"
void MusicManager::SetVolumeLevel(float vol)   // 0x00550a91
{
    VolumeLevel = vol;
    if (Current) {
        Current->AdjustVolume(vol); // 0x0054eeea
    }
}

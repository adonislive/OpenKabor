// 0x0054eeea MusicTrack::AdjustVolume (MMOBUGS MusicEntry::AdjustVolume; our earlier name AdjustSoundVolume(float), labelled
// SoundManager::AdjustSoundVolume): it runs on MusicManager's current track
#include "SoundAsset.h"
#include "MusicTrack.h"
// 0x0054eeea
void MusicTrack::AdjustVolume(float vol)   // 0x0054eeea (the asset's volume at once)
{ Asset->AdjustVolume(vol, 0); } // 0x0054f9fc

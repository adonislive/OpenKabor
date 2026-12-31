// 0x0054edfc SoundManager_StreamingGetVolumeLevel (MMOBUGS SoundManager::StreamingGetVolumeLevel; our earlier name
// SoundManager_getFloatValueAtOffset): the SoundManager's StreamVolume
#include "SoundManager.h"
float __fastcall SoundManager_StreamingGetVolumeLevel(void* pThis)   // 0x0054edfc; on purpose a fastcall free function on the SoundManager: its caller Mp3Manager::GetVolumeLevel 0x00550353 calls it so (?SoundManager_StreamingGetVolumeLevel@@YIMPAX@Z)
{
    return ((SoundManager*)pThis)->StreamVolume;
}

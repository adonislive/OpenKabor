// 0x00550353 Mp3Manager::GetVolumeLevel (MMOBUGS; our earlier name getSoundVolume): the song's volume, from SoundManager
#include "SoundManager.h"
float __fastcall SoundManager_StreamingGetVolumeLevel(void* pThis);   // the definer's declaration (?SoundManager_StreamingGetVolumeLevel@@YIMPAX@Z, 0x0054edfc)
#include "Mp3Manager.h"
float Mp3Manager::GetVolumeLevel()   // 0x00550353
{
    float v = SoundManager_StreamingGetVolumeLevel(SoundMgr);   // 0x0054edfc (the definer's fastcall free function, the object in ECX as before)
    return v;
}

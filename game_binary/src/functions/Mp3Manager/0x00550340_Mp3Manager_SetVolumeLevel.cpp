// 0x00550340 Mp3Manager::SetVolumeLevel (MMOBUGS; our earlier name SetAudioVolume): the song's volume, through SoundManager's stream
#include "SoundManager.h"
#include "Mp3Manager.h"
void Mp3Manager::SetVolumeLevel(float vol)   // 0x00550340
{
    SoundMgr->StreamingSetVolumeLevel(vol);   // 0x0054edce
}

// 0x005502d8 Mp3Manager::GetSongPosition (MMOBUGS; our earlier name GetStreamElapsedTime)
#include "SoundManager.h"
#include "Mp3Manager.h"
// 0x005502d8
int Mp3Manager::GetSongPosition()   // 0x005502d8 (ms)
{ return SoundMgr->StreamingGetSongPosition(); } // 0x0054ee1b

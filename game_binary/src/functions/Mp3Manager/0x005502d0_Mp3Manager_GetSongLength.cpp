// 0x005502d0 Mp3Manager::GetSongLength (MMOBUGS; our earlier name GetStreamDuration; Mp3Manager::Play 0x005501b8's file
// keeps a link-steering copy of it, tu_context_005501b8_1::twin)
#include "SoundManager.h"
#include "Mp3Manager.h"
// 0x005502d0
int Mp3Manager::GetSongLength()   // 0x005502d0 (ms)
{ return SoundMgr->StreamingGetSongLength(); } // 0x0054ee42

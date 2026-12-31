// 0x0055022c Mp3Manager::GetStreamingMp3Status (ours; MMOBUGS Status, a note)
#include "SoundManager.h"
#include "Mp3Manager.h"
// 0x0055022c
StreamingStatus Mp3Manager::GetStreamingMp3Status()   // 0x0055022c (0 none, 1 playing, 2 paused)
{ return SoundMgr->StreamingMp3Status(); } // 0x0054ee69

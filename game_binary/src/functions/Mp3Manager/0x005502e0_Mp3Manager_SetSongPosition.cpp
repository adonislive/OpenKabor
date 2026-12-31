// 0x005502e0 Mp3Manager::SetSongPosition (MMOBUGS; our earlier name setStreamPosition): ms, through SoundManager's stream
#include "SoundManager.h"
#include "Mp3Manager.h"
void Mp3Manager::SetSongPosition(int pos)   // 0x005502e0
{
    SoundMgr->StreamingSetSongPosition(pos);   // 0x0054ee03
}

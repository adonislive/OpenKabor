// 0x00550090 Mp3Manager::Mp3Manager (EqSoundManager's ctor news it with its SoundManager and MusicManager)
#include "Mp3Manager.h"
Mp3Manager::Mp3Manager(SoundManager* soundMgr, MusicManager* musicMgr)   // 0x00550090
{
    CurrentIndex = 0;
    MusicMgr = musicMgr;
    SoundMgr = soundMgr;
    EntryCount = 0;
    SingleSong = 0;
    Repeat = 1;
    NextOrderNumber = 0;
    Playing = 0;
    SortOrder = 0;
}

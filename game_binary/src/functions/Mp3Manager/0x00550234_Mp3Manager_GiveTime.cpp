// 0x00550234 Mp3Manager::GiveTime (once the song has ended: plays it again (SingleSong and Repeat), moves on to the
// next entry, or after the last one goes back to entry 0 (Repeat))
#include "SoundManager.h"
#include "Mp3Manager.h"
void Mp3Manager::GiveTime()   // 0x00550234
{
    if (!Playing)
        return;

    if (SoundMgr->StreamingMp3Status()) // 0x0054ee69
        return;

    if (SingleSong) {
        if (Repeat) {
            Play(); // 0x005501b8
        }
        return;
    }

    CurrentIndex++;
    if (CurrentIndex < EntryCount) {
        Play(); // 0x005501b8
    } else if (Repeat) {
        SetPosition(0); // 0x0055030d
    } else {
        CurrentIndex = 0;
    }
}

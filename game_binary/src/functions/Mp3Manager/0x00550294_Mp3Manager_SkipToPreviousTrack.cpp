
// 0x00550294 Mp3Manager::SkipToPreviousTrack (ours; MMOBUGS Back, a note): in the first
// 3 seconds of a song it goes to the entry before, wrapping; later it starts the song again
#include "Mp3Manager.h"
void Mp3Manager::SkipToPreviousTrack()   // 0x00550294
{
    if (EntryCount <= 0) return;
    int t = GetSongPosition();   // 0x005502d8
    if (t < 3000) {
        int n = EntryCount;
        int idx = (CurrentIndex + n - 1) % n;
        SetPosition(idx); // 0x0055030d
        return;
    }
    StopMusicAndUpdatePlayerState(); // 0x00550199
    Play(); // 0x005501b8
}

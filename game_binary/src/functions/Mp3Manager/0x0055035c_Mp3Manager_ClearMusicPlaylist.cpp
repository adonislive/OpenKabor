
// 0x0055035c Mp3Manager::ClearMusicPlaylist (ours; MMOBUGS DeleteAll, a note)
// Stops the song, deletes every entry, empties the list.

#include "Mp3Manager.h"
#include "AudioPlayer.h"
void Mp3Manager::ClearMusicPlaylist()   // 0x0055035c
{
    StopMusicAndUpdatePlayerState(); // 0x00550199
    for (int i = 0; i < EntryCount; i++) {
        delete Entries[i];  // 0x00550886 ~AudioPlayer, 0x005c63b3 operator delete
    }
    EntryCount = 0;
    CurrentIndex = 0;
}

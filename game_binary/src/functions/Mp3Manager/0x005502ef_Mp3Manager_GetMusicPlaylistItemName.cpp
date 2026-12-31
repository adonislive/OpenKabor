
// 0x005502ef Mp3Manager::GetMusicPlaylistItemName (ours; MMOBUGS GetName, a note: the entry's Name; 0 out of range)
#include "Mp3Manager.h"
#include "AudioPlayer.h"
char* Mp3Manager::GetMusicPlaylistItemName(int idx)   // 0x005502ef
{
    if (idx >= 0 && idx < EntryCount) {
        return Entries[idx]->Name;
    }
    return 0;
}

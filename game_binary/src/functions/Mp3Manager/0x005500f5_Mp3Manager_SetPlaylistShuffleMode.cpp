
// 0x005500f5 Mp3Manager::SetPlaylistShuffleMode (ours; MMOBUGS Sort, a note: 0 sorts Entries by the added order, 1 shuffles them; the song playing
// keeps its place as CurrentIndex)
#include <stdlib.h>  // rand (the real C runtime header)
#pragma optimize("y", off)


#include "Mp3Manager.h"
#include "AudioPlayer.h"
void Mp3Manager::SetPlaylistShuffleMode(enum SortOrder mode)   // 0x005500f5
{
    int i = 0;
    SortOrder = mode;
    if (EntryCount <= i) return;

    AudioPlayer* savedTrack = Entries[CurrentIndex];

    switch (mode) {
    case 0:
        qsort(Entries, EntryCount, sizeof(AudioPlayer*), (int (__cdecl*)(const void*, const void*))&ComparePlaylistItemsByTrackNumber);  // 0x005c6a4b, 0x005500cb; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        break;
    case 1:
        while (i < EntryCount) {
            Entries[i]->RandomKey = rand();  // 0x005c71c0
            i++;
        }
        qsort(Entries, EntryCount, sizeof(AudioPlayer*), (int (__cdecl*)(const void*, const void*))&ComparePlaylistItemsByRandomValue);  // 0x005c6a4b, 0x005500de; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        break;
    }

    if (GetStreamingMp3Status() == 1) {   // 0x0055022c
        int idx = 0;
        while (idx < EntryCount) {
            if (Entries[idx] == savedTrack) {
                CurrentIndex = idx;
                return;
            }
            idx++;
        }
    } else {
        SetPosition(0); // 0x0055030d
    }
}

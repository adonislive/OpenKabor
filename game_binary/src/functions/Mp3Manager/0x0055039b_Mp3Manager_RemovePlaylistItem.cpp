
// 0x0055039b Mp3Manager::RemovePlaylistItem (ours; MMOBUGS Delete, a note: stops the song when it is the one removed; CurrentIndex stays on the same entry)
// COMPILE_FLAGS: /O1

extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int n);

#include "Mp3Manager.h"
#include "AudioPlayer.h"
void Mp3Manager::RemovePlaylistItem(int itemIndex)   // 0x0055039b
{
    if (itemIndex < 0 || itemIndex >= EntryCount) return;

    int current = CurrentIndex;
    if (itemIndex == current) {
        StopMusicAndUpdatePlayerState(); // 0x00550199
    } else if (itemIndex < current) {
        CurrentIndex = current - 1;
    }

    delete Entries[itemIndex];  // 0x00550886 ~AudioPlayer, 0x005c63b3 operator delete

    EntryCount--;
    memmove(&Entries[itemIndex], &Entries[itemIndex + 1], (EntryCount - itemIndex) * sizeof(AudioPlayer*));

    if (CurrentIndex >= EntryCount) {
        CurrentIndex = EntryCount - 1;
    }
    if (CurrentIndex < 0) {
        CurrentIndex = 0;
    }
}

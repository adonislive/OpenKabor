
// 0x0055030d Mp3Manager::SetPosition (MMOBUGS): it stops, moves
// CurrentIndex to the entry, clamped to the list, and plays it

#include "Mp3Manager.h"
void Mp3Manager::SetPosition(int index)   // 0x0055030d
{
    StopMusicAndUpdatePlayerState(); // 0x00550199
    CurrentIndex = index;
    if (index >= EntryCount)
        CurrentIndex = EntryCount - 1;
    if (CurrentIndex < 0)
        CurrentIndex = 0;
    Play(); // 0x005501b8
}

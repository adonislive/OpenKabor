// 0x0055027d Mp3Manager::SkipToNextTrack (ours; MMOBUGS Next, a note)
#include "Mp3Manager.h"
// 0x0055027d
void Mp3Manager::SkipToNextTrack()   // 0x0055027d (wraps to entry 0)
{
    if (EntryCount > 0) {
        SetPosition((CurrentIndex + 1) % EntryCount); // 0x0055030d
    }
}

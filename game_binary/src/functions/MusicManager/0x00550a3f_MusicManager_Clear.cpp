// 0x00550a3f MusicManager::Clear (removes every track on an asset; EqSoundManager::ReleaseZoneSpecificMidi 0x004d5fbb calls it)
#include "MusicManager.h"
#include "MusicTrack.h"
void MusicManager::Clear(SoundAsset* asset)   // 0x00550a3f
{
    MusicTrack** prev = &Head;
    MusicTrack* node = Head;
    while (node) {
        MusicTrack* nxt = node->Next;
        if (node->Asset == asset) {
            *prev = nxt;
            delete node;   // ~MusicTrack 0x0054eee2, then operator delete 0x005c63b3
            if (Current == node)
                Current = 0;
        } else {
            prev = &node->Next;
        }
        node = nxt;
    }
}

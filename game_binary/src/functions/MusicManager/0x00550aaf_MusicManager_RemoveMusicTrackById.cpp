// 0x00550aaf MusicManager::RemoveMusicTrackById (ours; MMOBUGS Clear(int), a note: Set 0x00550af8 and ~SoundEmitter 0x0054fce9 call it)
#include "MusicManager.h"
#include "MusicTrack.h"
void MusicManager::RemoveMusicTrackById(int trackId)   // 0x00550aaf
{
    MusicTrack** prev = &Head;
    MusicTrack* node = Head;
    while (node) {
        MusicTrack* nxt = node->Next;
        if (node->Id == trackId) {
            *prev = nxt;
            delete node;   // ~MusicTrack 0x0054eee2, then operator delete 0x005c63b3
            if (Current == node)
                Current = 0;
            return;
        }
        prev = &node->Next;
        node = nxt;
    }
}

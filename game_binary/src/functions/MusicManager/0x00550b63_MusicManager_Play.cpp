
// 0x00550b63 MusicManager::Play (selects and arms the track with this id, then GiveTime; nothing when the id has no track)
#include "MusicManager.h"
#include "MusicTrack.h"
void MusicManager::Play(int trackId)   // 0x00550b63
{
    MusicTrack* node = Head;
    while (node) {
        if (node->Id == trackId) {
            node->Pending = 1;
            node->Selected = 1;
            GiveTime(); // 0x005509ae
            return;
        }
        node = node->Next;
    }
}

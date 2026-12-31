
// 0x00550b86 MusicManager::Stop (unselects the track with this id, then GiveTime either way)
#include "MusicManager.h"
#include "MusicTrack.h"
void MusicManager::Stop(int trackId)   // 0x00550b86
{
    MusicTrack* p = Head;
    while (p) {
        if (p->Id == trackId) {
            p->Selected = 0;
            break;
        }
        p = p->Next;
    }
    GiveTime(); // 0x005509ae
}

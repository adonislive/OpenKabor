
// 0x00550af8 MusicManager::Set
// 9 stack params, SEH, this in ESI

#pragma optimize("s", on)
#include "MusicManager.h"
#include "MusicTrack.h"
// 0x00550af8
void MusicManager::Set(int id, SoundAsset* asset, int sequence, int loopCount, int priority, int fadeIn, int crossFade, int fadeOut, int pool)   // 0x00550af8 (replaces the track with this id; asset 0 leaves none)
{
    RemoveMusicTrackById(id);   // 0x00550aaf
    if (asset != 0) {
        MusicTrack* track = new MusicTrack(id, asset, sequence, loopCount, priority, fadeIn, crossFade, fadeOut, pool);   // 0x0054ee92
        track->Next = Head;
        Head = track;
    }
}
#pragma optimize("", on)

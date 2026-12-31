// MusicTrack.h -- shared class header.
// One registered piece of music on MusicManager's list (MMOBUGS MusicManager::MusicEntry): which asset, how to play it.
// No base, no vtable; 0x30 bytes (MusicManager::Set news it). Fields from our code.
#ifndef MUSICTRACK_H
#define MUSICTRACK_H

#include "CXStr.h"
#include "CXRect.h"

class SoundAsset;

class MusicTrack {
public:
    MusicTrack(int, SoundAsset*, int, int, int, int, int, int, int);   // 0x0054ee92 (id, asset, sequence, loop count, priority, fade in, cross-fade, fade out, pool); MusicManager::Set news it
    ~MusicTrack();                                                            // 0x0054eee2 (releases the asset)
    void FadeIn(float);                                                       // 0x0054eeff (starts the asset, or adjusts it while it plays)
    void FadeOut(bool);                                                       // 0x0054ef5f (fades to 0: over FadeOutTime if true, CrossFadeTime if false)
    void AdjustVolume(float);                                                 // 0x0054eeea (the asset's volume at once)

    char Pending;                       // +0x00  Play sets it; GiveTime starts the track while it is set (the ctor does not store it)
    int LoopCount;                      // +0x04  SoundControl.LoopCount; 0 keeps the track armed
    int PoolNumber;                     // +0x08  SoundControl.PoolNumber: 1 with mp3, 0 with xmi
    int Id;                             // +0x0C  the music id (Play / Stop / RemoveMusicTrackById find by it)
    SoundAsset* Asset;                  // +0x10  the ctor adds a reference; Clear compares it
    int SequenceNumber;                 // +0x14  SoundControl.SequenceNumber (a sequence inside gl.xmi)
    int Priority;                       // +0x18  GiveTime picks the selected track with the lowest
    char Selected;                      // +0x1C  Play 1, Stop 0; GiveTime looks only at selected tracks
    int FadeInTime;                     // +0x20  milliseconds, as are the next two
    int CrossFadeTime;                  // +0x24  the fade when another track replaces it, or the manager is off
    int FadeOutTime;                    // +0x28  the fade when nothing replaces it
    MusicTrack* Next;                   // +0x2C  MusicManager's list
};                                      // 0x30 bytes

#endif // MUSICTRACK_H

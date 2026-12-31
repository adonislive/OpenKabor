// MusicManager.h -- shared class header.
// Decides which one piece of music plays: a list of MusicTrack, the selected one with the lowest Priority wins.
// No base, no vtable; 0x10 bytes (EqSoundManager's ctor news it). Fields from our code.
#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include "CXStr.h"
#include "CXRect.h"

class MusicTrack; class SoundAsset;

class MusicManager {
public:
    MusicManager();                                                           // 0x00550975
    ~MusicManager();                                                          // 0x00550988
    void GiveTime();                                                          // 0x005509ae
    void Clear(SoundAsset*);                                                  // 0x00550a3f (removes every track on that asset)
    void SetVolumeLevel(float);                                               // 0x00550a91
    void RemoveMusicTrackById(int);                                           // 0x00550aaf
    void Set(int, SoundAsset*, int, int, int, int, int, int, int);            // 0x00550af8 (id, asset, sequence, loop count, priority, fade in, cross-fade, fade out, pool)
    void Play(int);                                                           // 0x00550b63
    void Stop(int);                                                           // 0x00550b86
    void Enable(bool);                                                        // 0x00550ba6 (sets Enabled, then GiveTime 0x005509ae; MMOBUGS)

    MusicTrack* Head;                   // +0x00  the track list (Set pushes on it)
    MusicTrack* Current;                // +0x04  the track GiveTime chose
    float VolumeLevel;                  // +0x08  1.0 from the ctor; SetVolumeLevel 0x00550a91 stores it
    char Enabled;                       // +0x0C  1 from the ctor; 0 while an mp3 stream plays (Mp3Manager)
};                                                                // 0x10 bytes

#endif // MUSICMANAGER_H

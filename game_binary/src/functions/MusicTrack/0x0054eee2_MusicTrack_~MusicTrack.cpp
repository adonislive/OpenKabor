
// 0x0054eee2 MusicTrack::~MusicTrack (our earlier label SoundObject::ReleaseSoundObject): it runs
// on a MusicTrack and drops its asset reference; MusicManager's list walks delete the tracks; MMOBUGS MusicEntry::~MusicEntry)
#include "MusicTrack.h"
#include "SoundAsset.h"
MusicTrack::~MusicTrack()   // 0x0054eee2
{ Asset->Release(); } // 0x0054efb2

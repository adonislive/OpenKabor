
// 0x0054ee92 MusicTrack::MusicTrack
// 9 stack args, RET 0x24. The store order is the original's, not field order; Pending is not stored
#include "MusicTrack.h"
#include "SoundManager.h"
#include "SoundAsset.h"
MusicTrack::MusicTrack(int id, SoundAsset* asset, int sequence, int loopCount, int priority, int fadeIn, int crossFade, int fadeOut, int pool)   // 0x0054ee92
{
    LoopCount = loopCount;
    PoolNumber = pool;
    Id = id;
    Asset = asset;
    asset->AddRef(); // 0x00554f63
    Selected = 0;
    SequenceNumber = sequence;
    Priority = priority;
    Next = 0;
    FadeInTime = fadeIn;
    CrossFadeTime = crossFade;
    FadeOutTime = fadeOut;
}

#include "SoundAsset.h"
#include "MusicTrack.h"

// 0x0054eeff MusicTrack::FadeIn (MMOBUGS MusicEntry::FadeIn; our earlier name PlayOrAdjustSoundVolume, labelled on SoundObject)

struct SoundCtrl_pav {   // SoundControl as this file fills it; on purpose here: AudioObject.h only declares SoundControl
    float Volume;          // +0x00
    int FadeTime;          // +0x04
    int LoopCount;         // +0x08
    int SequenceNumber;    // +0x0C
    char pad_10[0x18];
    int PoolNumber;        // +0x28
};

struct SoundControl { public: SoundControl(); };   // the ctor by its link name (??0SoundControl@@QAE@XZ, 0x0054fb46)
// 0x0054eeff
void MusicTrack::FadeIn(float volume)   // 0x0054eeff (the asset playing: adjust over FadeInTime; else start it)
{
    if (Asset->IsPlaying()) {   // 0x0054f9f0
        Asset->AdjustVolume(volume, FadeInTime); // 0x0054f9fc
    } else {
        SoundCtrl_pav ctrl;
        ((SoundControl*)(&ctrl))->SoundControl::SoundControl(); // 0x0054fb46
        ctrl.PoolNumber = PoolNumber;
        ctrl.FadeTime = FadeInTime;
        ctrl.LoopCount = LoopCount;
        ctrl.SequenceNumber = SequenceNumber;
        ctrl.Volume = volume;
        Asset->Play((SoundControl*)(&ctrl)); // 0x0054fa27
    }
}

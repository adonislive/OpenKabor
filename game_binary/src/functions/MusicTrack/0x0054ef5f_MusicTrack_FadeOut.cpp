#include "SoundAsset.h"
#include "MusicTrack.h"

// 0x0054ef5f MusicTrack::FadeOut (MMOBUGS MusicEntry::FadeOut; our earlier name AdjustSoundVolume(bool), labelled on SoundObject)
// 0x0054ef5f
void MusicTrack::FadeOut(bool fadeOut)   // 0x0054ef5f (fades the asset to 0)
{
    if (fadeOut) {
        Asset->AdjustVolume(0.0f, FadeOutTime); // 0x0054f9fc
    } else {
        Asset->AdjustVolume(0.0f, CrossFadeTime); // 0x0054f9fc
    }
}

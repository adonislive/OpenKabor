// 0x0054ff89 SoundEmitter::ReleaseLoopingSound (MMOBUGS; our earlier name StopAndReleaseSound): it fades LoopingInstance out
// and releases it
#include "SoundEmitter.h"
#include "AudioObject.h"
void SoundEmitter::ReleaseLoopingSound()   // 0x0054ff89
{
    if (LoopingInstance) {
        LoopingInstance->AdjustVolume(0.0f, FadeOutTime);   // AudioObject vtable slot 5: fade out over FadeOutTime
        LoopingInstance->Release(); // 0x0054efb2
        LoopingInstance = 0;
    }
}


// 0x0054f9fc SoundAsset::AdjustVolume
// 2 stack params (float, int), RET 8: calls AudioObject slot 5 on every instance

#include "SoundAsset.h"
#include "AudioObject.h"

void SoundAsset::AdjustVolume(float volume, int fadeTime)   // 0x0054f9fc
{
    AudioObject* node = Instances;
    while (node) {
        node->AdjustVolume(volume, fadeTime);   // AudioObject slot 5
        node = node->Next;
    }
}

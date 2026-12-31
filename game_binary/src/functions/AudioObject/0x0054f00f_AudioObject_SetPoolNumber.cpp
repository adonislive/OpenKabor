
// 0x0054f00f AudioObject::SetPoolNumber (Mac SoundInstance::SetPoolNumber), and EmitterManager::SetVolumeLevel folded on it
#include "AudioObject.h"
// 0x0054f00f
void AudioObject::SetPoolNumber(int number)   // 0x0054f00f (AudioObject vtable 0x005e8e00 slot 2, the primary name since)
{
    PoolNumber = number;
}

#include "EmitterManager.h"
void EmitterManager::SetVolumeLevel(float level)   // the same code (store at +0x10), folded -- EqSoundManager::SetWaveVolume 0x004d60a9 calls this name (compiler_generated.txt fold line)
{
    VolumeLevel = level;
}

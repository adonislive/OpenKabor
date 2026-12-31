
// 0x0054f019 AudioObject::SetSoundAsset (Mac SoundInstance::SetSoundAsset)
// Pattern: a setter (member function, ECX=this) with a conditional virtual call before the assignment
//   if (Asset != newAsset) { GuaranteeStopped(); Asset = newAsset; }
// Registers: this=ESI, level=EDI (both callee-saved)

class SoundAsset;
#include "AudioObject.h"

// 0x0054f019
void AudioObject::SetSoundAsset(SoundAsset* newAsset)
{
    if (Asset != newAsset) {
        GuaranteeStopped();   // the slot 8 virtual call: a new asset stops the sound
        Asset = newAsset;
    }
}

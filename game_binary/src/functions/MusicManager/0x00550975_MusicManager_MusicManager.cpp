
// 0x00550975 MusicManager::MusicManager (our earlier labels initializeSoundParameters, SoundParams_t)
#include "MusicManager.h"
// 0x00550975
MusicManager::MusicManager() {   // 0x00550975 (EqSoundManager's ctor news it)
    Head = 0;
    Current = 0;
    VolumeLevel = 1.0f;
    Enabled = 1;
}


// 0x004d6427 EqSoundManager_OldMp3GetSelection
// MMOBUGS's list names it (EQClasses.cpp:4669, SoundAsset* (int), the same arguments); Mac and PPC have none. Ours was
// getSoundAssetById. It returns mp3 number n (1-based), loading it on first use. Caller: CreateOldEmitter 0x004d5b50.


#include "EqSoundManager.h"
SoundAsset* EqSoundManager::OldMp3GetSelection(int soundId)   // 0x004d6427
{
    if (!Disabled) {
        soundId--;
        if (soundId >= 0) {
            if (soundId < Mp3Count) {
                if (!Mp3Assets[soundId]) {
                    Mp3Assets[soundId] = GetAsset(Mp3Names[soundId]); // 0x004d5ea6
                }
                return Mp3Assets[soundId];
            }
        }
    }
    return 0;
}

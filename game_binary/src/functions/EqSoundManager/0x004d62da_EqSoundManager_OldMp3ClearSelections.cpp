// 0x004d62da EqSoundManager_OldMp3ClearSelections
// MMOBUGS's list names it (EQClasses.cpp:4660, right after UpdateEmitterStates, as here); Mac and PPC have none. Ours was
// SetCurrentZone5. It stops and frees the loaded mp3s (Mp3Assets). Callers: SetCurrentZone 0x004d5512, OldMp3Terminate 0x004d641b.
#include "EqSoundManager.h"
#include "SoundObject.h"
#include "SoundAsset.h"
void EqSoundManager::OldMp3ClearSelections()   // 0x004d62da
{
    if (!Disabled) {
        int i = 0;
        if (Mp3Count > 0) {
            do {
                if (Mp3Assets[i]) {
                    Mp3Assets[i]->Stop(); // 0x0054fb38
                    Mp3Assets[i]->Release(); // 0x0054efb2
                    Mp3Assets[i] = 0;
                }
                i++;
            } while (i < Mp3Count);
        }
    }
}

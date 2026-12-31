
// 0x004d641b EqSoundManager_OldMp3Terminate
// MMOBUGS's list names it (EQClasses.cpp:4666, right after OldMp3Init, as here); Mac and PPC have none. Ours was
// CheckAndResetCurrentZone. It clears the mp3s (OldMp3ClearSelections 0x004d62da). Caller: ~EqSoundManager 0x004d4ba8.
#include "EqSoundManager.h"
void EqSoundManager::OldMp3Terminate()   // 0x004d641b
{
    if (!Disabled) {
        OldMp3ClearSelections(); // 0x004d62da
    }
}

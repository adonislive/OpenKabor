#include "EqSoundManager.h"

// 0x004d5050 EqSoundManager_GetMusicId
// MMOBUGS's list (EQClasses.cpp:4537) names it; Mac's and PPC's strings have no name for it. Ours was
// IncrementSoundEmitterCounter. It returns NextMusicId and advances it.
int EqSoundManager::GetMusicId()   // 0x004d5050
{
    return NextMusicId++;
}

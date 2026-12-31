
// 0x004d5245 EqSoundManager_WaveGet
// MMOBUGS's list (EQClasses.cpp:4558, WaveGet(int)) names it; Mac's and PPC's strings have no name for it. Ours was SetAsset,
// though it sets nothing: it returns Waves[id].Asset (SoundEmitter::SetAsset 0x00550049 is another class's and keeps its name).
#include "EqSoundManager.h"
// 0x004d5245
SoundAsset* EqSoundManager::WaveGet(int id)   // 0x004d5245 (it returns the wave slot's asset)
{
    return Waves[id].Asset;
}

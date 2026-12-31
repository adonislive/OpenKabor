#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x004d5170 EqSoundManager_WaveIsPlaying
// Mac (__ZN14EqSoundManager13WaveIsPlayingEi), PPC (WaveIsPlaying__14EqSoundManagerFi) and MMOBUGS's list (EQClasses.cpp:4549)
// name it, with the same signature; ours was IsSoundPlaying. It tests a wave slot.
#include "EqSoundManager.h"
#include "SoundAsset.h"
char EqSoundManager::WaveIsPlaying(int soundId)   // 0x004d5170
{
    SoundAsset* obj = Waves[soundId].Asset;
    if (obj) {
        return obj->IsPlaying(); // 0x0054f9f0
    }
    return 0;
}

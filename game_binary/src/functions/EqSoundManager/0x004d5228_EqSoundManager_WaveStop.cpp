#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x004d5228 EqSoundManager_WaveStop
#include "EqSoundManager.h"
#include "SoundAsset.h"
void EqSoundManager::WaveStop(int soundId)   // 0x004d5228
{
    if (!Disabled) {
        if (Waves[soundId].Asset) {
            Waves[soundId].Asset->Stop(); // 0x0054fb38
        }
    }
}

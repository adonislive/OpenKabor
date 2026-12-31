#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x004d61e0 EqSoundManager_EmitterSetWind
#include "EqSoundManager.h"
// It takes bool, as MMOBUGS, Mac and PPC declare it (ours took char).
void EqSoundManager::EmitterSetWind(bool val)   // 0x004d61e0
{
    if (!Disabled) {
        Windy = val;
        UpdateEmitterStates(); // 0x004d6234
    }
}

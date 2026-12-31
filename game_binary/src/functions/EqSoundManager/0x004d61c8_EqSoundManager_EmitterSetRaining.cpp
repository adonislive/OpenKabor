#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x004d61c8 EqSoundManager_EmitterSetRaining
#include "EqSoundManager.h"
// It takes bool, as MMOBUGS, Mac and PPC declare it (ours took char).
void EqSoundManager::EmitterSetRaining(bool val)   // 0x004d61c8
{
    if (!Disabled) {
        Raining = val;
        UpdateEmitterStates(); // 0x004d6234
    }
}

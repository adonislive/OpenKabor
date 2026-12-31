
// 0x004d6071 EqSoundManager_SetEffectsLevel
#include "EqSoundManager.h"
#include "EmitterManager.h"
void EqSoundManager::SetEffectsLevel(float level)   // 0x004d6071
{
    if (!Disabled) {
        EffectsLevel = level;
        EmitterMgr->SetEffectsLevel(level);   // 0x00550951
    }
}

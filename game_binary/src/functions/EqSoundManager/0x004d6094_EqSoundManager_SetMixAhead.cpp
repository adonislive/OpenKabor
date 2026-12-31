// 0x004d6094 EqSoundManager_SetMixAhead
#include "EqSoundManager.h"
#include "SoundManager.h"
void EqSoundManager::SetMixAhead(int param)   // 0x004d6094
{
    if (Disabled) return;
    SoundMgr->SetMixAhead(param); // 0x0054ea8d
}

// 0x004d60f6 EqSoundManager_SetListenerEnvironment
#include "EqSoundManager.h"
#include "SoundManager.h"
// It takes EnvironmentType, as Mac, PPC and MMOBUGS declare it (ours took int).
void EqSoundManager::SetListenerEnvironment(EnvironmentType env)   // 0x004d60f6
{
    if (!Disabled) {
        SoundMgr->SetListenerEnvironment(env); // 0x0054eac0
    }
}


// 0x004d6137 EqSoundManager_SetListenerEnvironmentHigh
// thiscall, 0 stack params
// Checks Disabled, calls SetListenerEnvironment 0x004d60f6, conditionally updates EnvState and calls UpdateEmitterStates 0x004d6234

#include "EqSoundManager.h"
void EqSoundManager::SetListenerEnvironmentHigh()   // 0x004d6137
{
    if (Disabled == 0) {
        SetListenerEnvironment((EnvironmentType)EnvHigh); // 0x004d60f6
        if (EnvState != 2) {
            EnvState = 2;
            UpdateEmitterStates(); // 0x004d6234
        }
    }
}

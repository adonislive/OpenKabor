
// 0x004d6163 EqSoundManager_SetListenerEnvironmentOutside
// Same pattern as High, but uses EnvOutside and EnvState 1

#include "EqSoundManager.h"
void EqSoundManager::SetListenerEnvironmentOutside()   // 0x004d6163
{
    if (Disabled == 0) {
        SetListenerEnvironment((EnvironmentType)EnvOutside); // 0x004d60f6
        if (EnvState != 1) {
            EnvState = 1;
            UpdateEmitterStates(); // 0x004d6234
        }
    }
}

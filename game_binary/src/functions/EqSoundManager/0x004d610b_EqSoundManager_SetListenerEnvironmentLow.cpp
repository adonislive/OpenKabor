
// 0x004d610b EqSoundManager_SetListenerEnvironmentLow
// 0x004d6137 EqSoundManager_SetListenerEnvironmentHigh
// 0x004d6163 EqSoundManager_SetListenerEnvironmentOutside
#include "EqSoundManager.h"
void EqSoundManager::SetListenerEnvironmentLow()   // 0x004d610b
{
    if(Disabled) return;
    SetListenerEnvironment((EnvironmentType)EnvLow); // 0x004d60f6
    if(EnvState != 3) { EnvState = 3; UpdateEmitterStates(); } // 0x004d6234
}

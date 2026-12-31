
// 0x004d61f8 EqSoundManager_EmitterSetNight
// MMOBUGS (EQClasses.cpp:4648), Mac (__ZN14EqSoundManager15EmitterSetNightEb) and PPC name it; ours was SetSoundEnvironmentMode.
// It keeps char: bool, as all three declare it, makes its caller CDisplay::SetupEmitterEnvironment 0x004aa957 5 bytes longer
// (tried, 0 of 4). It sets TimeOfDay (1 day, 2 night) and re-tests the emitters. Caller: CDisplay::SetupEmitterEnvironment 0x004aa957.
// thiscall, 1 stack param
#include "EqSoundManager.h"
// 0x004d61f8
void EqSoundManager::EmitterSetNight(char isNight)   // 0x004d61f8
{
    if (Disabled) return;
    int mode = (isNight != 0) + 1;
    if (TimeOfDay != mode) {
        TimeOfDay = mode;
        UpdateEmitterStates(); // 0x004d6234
    }
}

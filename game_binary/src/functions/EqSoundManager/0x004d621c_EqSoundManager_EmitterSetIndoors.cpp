
// 0x004d621c EqSoundManager_EmitterSetIndoors
// MMOBUGS (EQClasses.cpp:4654), Mac (__ZN14EqSoundManager17EmitterSetIndoorsEb) and PPC name it; ours was
// setSoundEmitterUnderwater (nothing here is about water). It keeps char: bool, as all three declare it, makes its caller
// CDisplay::SetupEmitterEnvironment 0x004aa957 5 bytes longer (tried, 0 of 4). It sets Indoors and re-tests the emitters. Caller:
// CDisplay::SetupEmitterEnvironment 0x004aa957.
#include "EqSoundManager.h"
// 0x004d621c
void EqSoundManager::EmitterSetIndoors(char isIndoors)   // 0x004d621c
{
    if(!Disabled) {
        Indoors = isIndoors;
        UpdateEmitterStates(); // 0x004d6234
    }
}

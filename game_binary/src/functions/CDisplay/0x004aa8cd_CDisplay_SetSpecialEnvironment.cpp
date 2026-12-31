#include "EqSoundManager.h"
#include "CDisplay.h"

// 0x004aa8cd
void CDisplay::SetSpecialEnvironment(int environmentType) {
    g_pEqSoundManager->SetListenerEnvironment((EnvironmentType)environmentType); // 0x004d60f6
    SpecialEnvironment = 1;
}

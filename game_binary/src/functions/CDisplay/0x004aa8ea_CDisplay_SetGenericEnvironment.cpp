#include "EqSoundManager.h"
#include "EQPlayer.h"
#include "CDisplay.h"
// 0x004aa8ea CDisplay_SetGenericEnvironment
#include "EQPMInfo.h"

// 0x004aa8ea
void CDisplay::SetGenericEnvironment() {
    SpecialEnvironment = 0;
    EQPlayer* self = g_pSelf;
    if (self) {
        EQPMInfo* actor = self->ActorInfo;
        float diff = actor->ZCeiling - actor->FloorZ;
        int altitude = (int)((diff < 0.0f) ? -diff : diff);
        if (altitude <= 0x1f4) {
            if (altitude <= 0x14) {
                g_pEqSoundManager->SetListenerEnvironmentLow(); // 0x004d610b
                return;
            }
            if (Indoors) {
                g_pEqSoundManager->SetListenerEnvironmentHigh(); // 0x004d6137
            } else {
                g_pEqSoundManager->SetListenerEnvironmentOutside(); // 0x004d6163
            }
            return;
        }
        g_pEqSoundManager->SetListenerEnvironmentOutside(); // 0x004d6163
    }
}

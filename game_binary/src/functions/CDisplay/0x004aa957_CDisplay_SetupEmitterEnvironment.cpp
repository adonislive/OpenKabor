#include "EqSoundManager.h"
#include "EQPlayer.h"
extern const float g_0x005e8550;  // .rdata: the binary keeps it read-only, so const
extern int g_0x0063d6dc; // best guess: null_00000000h_0063d6dc

// 0x004aa957 CDisplay::SetupEmitterEnvironment
#include "CDisplay.h"
#include "EQWorldData.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0

#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetActorScaledAmbient


// 0x004aa957
void CDisplay::SetupEmitterEnvironment() {
    int curTime = EqGetTime();
    unsigned int elapsed = g_0x0063d6dc - curTime;
    if (elapsed > 0x1f4) {
        g_0x0063d6dc = EqGetTime();
        EQPMInfo* actor = g_pSelf->ActorInfo;
        float ambient = s3dGetActorScaledAmbient(   // 0x007f982c
            g_pDisplay->World, g_pDisplay->RenderContext, (int)actor->ActorInstance);
        int indoors;
        if (ambient < *(float*)&g_0x005e8550)
            indoors = 1;
        else
            indoors = 0;
        Indoors = (char)indoors;
        g_pEqSoundManager->EmitterSetIndoors(indoors); // 0x004d621c (sets EqSoundManager::Indoors)
        unsigned char hour = g_pEQWorldData->Hour;
        int night;
        if (hour <= 4 || hour >= 0x13)
            night = 1;
        else
            night = 0;
        g_pEqSoundManager->EmitterSetNight(night); // 0x004d61f8 (sets TimeOfDay: 2 night, 1 day)
    }
}

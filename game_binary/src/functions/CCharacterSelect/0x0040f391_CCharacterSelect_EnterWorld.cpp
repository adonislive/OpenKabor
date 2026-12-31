#include "EQ_CharSelS.h"
#include "EQPlayer.h"
#include "CCharacterSelect.h"
#include "CDisplay.h"
#include "EQPMInfo.h"

// 0x0040f391 CCharacterSelect_EnterWorld
void CCharacterSelect::EnterWorld()
{
    if (IsValidCharacterSelected()) { // 0x0040f4b0
        int actor = (int)g_pSelf->ActorInfo->LightInfo;
        if (actor) {
            g_pDisplay->DeleteLight(actor);
            g_pSelf->ActorInfo->LightInfo = (void*)(0);
        }
        EnterWorldRequested = 1;
        Deactivate();
    }
}

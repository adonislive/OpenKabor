#include "EQ_Item.h"
#include "EQPlayer.h"
#include <string.h>  // strcmp (the real C runtime header)
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // best guess: EQ_ZONE_ID
#include "CDisplay.h"
// 0x0050baed EQPlayer_bodyEnvironmentChange
extern "C" char g_0x00604d7c;
extern "C" char g_0x00604d74;

#include "CEverQuest.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"



void EQPlayer::bodyEnvironmentChange(unsigned char envType)   // 0x0050baed
{
    EQ_PC*charInfo = (EQ_PC*)CharInfo;
    ActorInfo->PreviousBodyEnvironment = ActorInfo->BodyEnvironment;
    ActorInfo->BodyEnvironment = envType;
    if (LevitationState == 3) {
        if (ActorInfo->BodyEnvironment >= 5) {
            ActorInfo->IsAffectedByGravity = 0;
        } else {
            ActorInfo->IsAffectedByGravity = 1;
        }
    }
    if (envType == 5 || envType == 6 || envType == 7 || envType == 8 ||
        (envType > 8 && envType <= 0xa)) {
        if ((int)ActorInfo->LightInfo != 0) {
            unsigned char plt = LightType;
            if (plt == 1 || plt == 2 || plt == 4 || plt == 6) {
                if ((int)this == (int)g_pSelf && charInfo != 0) {
                    EQ_Item* item = charInfo->Inventory[14];
                    if (item != 0) {
                        if (strcmp(item->IDFile, &g_0x00604d7c) == 0) {  // 0x005c6940
                            g_pDisplay->UpdateItemSlot(this, 8, (int)(&g_0x00604d74));
                        }
                    }
                    g_pDisplay->DeleteLight((int)ActorInfo->LightInfo);
                    ActorInfo->LightInfo = 0;
                    LightType = 0;
                    g_pEverQuest->SendLightInfo(this, 0); // 0x005439c2
                }
            }
        }
    }
    if (Type == 1 && StartWorldDisplayZoneIndex == 0x47 && ActorInfo != 0 && Race != RACE_HORSE) {   // 0x007b9648
        ActorInfo->IsAffectedByGravity = 0;
        LevitationState = 1;
    }
}

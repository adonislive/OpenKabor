#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
// 0x004b079f CDisplay_AttachPlayerToPlayerDag
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetDagSprite
#include "EQPlayer.h"
#include "EQPMInfo.h"
#pragma optimize("y", off)
// 0x004b079f
int CDisplay::AttachPlayerToPlayerDag(EQPlayer* rider, EQPlayer* mount, int attachPoint)
{
    if (rider && mount && (int)rider->ActorInfo->ActorInstance != 0) {
        if (attachPoint == 0) {
            if ((short)mount->Race != RACE_HORSE)
                return 0;
            EQPMInfo* rActor = rider->ActorInfo;
            if ((int)(rActor)->Mount != (int)mount) {
                if (rider->HasInvalidRiderTexture()) // 0x0051fca6
                    return 0;
                if (mount->IsUntexturedHorse()) // 0x0051fc6d
                    return 0;
            }
            EQPMInfo* mActor = mount->ActorInfo;
            attachPoint = (int)(mActor)->DagPelvisPoint;
            if (attachPoint == 0) {
                char actorTag[16];
                char dagName[64];
                mount->GetActorTag(actorTag); // 0x0050845d
                sprintf(dagName, "%sRIDER_DAG", actorTag);  // 0x005c5f6c; 0x0060521c
                attachPoint = _imp__t3dGetHierarchicalSpriteDagByName((int)mount->ActorInfo->ModelInfo, dagName);   // 0x007f9a0c
                mount->ActorInfo->DagPelvisPoint = (void*)(attachPoint);
                if (attachPoint == 0)
                    return 0;
            }
        }
        EQPMInfo* rActor2 = rider->ActorInfo;
        int riderDag = (int)(rActor2)->ModelInfo;
        if (riderDag != 0) {
            if ((int)(rActor2)->Mount == (int)mount)
                riderDag = 0;
            t3dSetDagSprite(attachPoint, riderDag);   // 0x007f9b14
            return 1;
        }
    }
    return 0;
}
#pragma optimize("", on)

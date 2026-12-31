#include "EQPlayer.h"

// 0x004b4a20 CDisplay_SetupEQPlayers
#include "CDisplay.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "EQPMInfo.h"


// 0x004b4a20
void CDisplay::SetupEQPlayers() {
    EQPlayer* entity = g_pEntityList;
    while (entity) {
        if ((int)(entity)->ActorInfo) {
            float zPlus = entity->Z;
            zPlus += 1.0f;   // 0x005e780c
            float floorZ = g_pDisplay->GetFloorHeight( // 0x004b395c
                entity->Y, entity->X, zPlus);
            EQPMInfo* actor = (entity)->ActorInfo;
            actor->FloorZ = floorZ;
            actor = (entity)->ActorInfo;
            if (actor->FloorZ == (-1.0e+27f))   // 0x005e76f4
                actor->FloorZ = 1.0f;
            actor = (entity)->ActorInfo;
            actor->PhysicsTimer = 0;
            int time = EqGetTime();
            actor = (entity)->ActorInfo;
            actor->LastRenderTime = time;
        }
        entity = entity->Next;
    }
}

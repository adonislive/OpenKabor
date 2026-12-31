#include "EQPlayer.h"
#include "EQ_PC.h"
extern const float g_0x005e85fc;   // 0x005e85fc .rdata 513.0f (limit float; const: the binary holds it in .rdata; defined in CDisplay_data.cpp)
extern const float g_0x005e8600;   // 0x005e8600 .rdata 999999.0f (limit float; const; defined in CDisplay_data.cpp)

// 0x004b43e1 CDisplay_DoTeleportB

#include "CDisplay.h"
extern "C" {
    extern int g_pEverQuest;   // CEverQuest* (defined in EQMisc_data.cpp)
}

#include "CEverQuest.h"
#include "EQPMInfo.h"



#pragma optimize("y", off)
// 0x004b43e1
char CDisplay::DoTeleportB(EQPlayer* entity, int zoneId, float destY, float destX, float destZ, float destHeading, char* debugMsg, int flags)
{
    int zero = 0;
    if (entity != (EQPlayer*)zero && (char)entity->StandingState != 0x66 && (char)entity->IsLinkDead == (char)zero) {
        float limit = g_0x005e8600;
        if (destY < limit) entity->Y = destY;
        if (destX < limit) entity->X = destX;
        if (destZ < limit) entity->Z = destZ;
        if (destHeading < g_0x005e85fc) entity->Heading = destHeading;

        if (g_pEverQuest->GameState == 1 || zoneId == (int)entity->ZoneId) {
            UpdatePlayerActor(entity); // 0x004af76e
            entity->ActorInfo->LastCollisionType = (char)zero;
            entity->ActorInfo->AttachedEntity = (EQPlayer*)zero;
            entity->ActorInfo->CurrentSwitch = (EQSwitch*)zero;
            float z = entity->Z;
            z += 1.0f;   // 0x005e780c
            float floorH = (this->*(float (CDisplay::*)(int, float, float, float, char))&CDisplay::GetPlayerFloorHeight)((int)entity, entity->Y,   // 0x004b3a84 (definer takes int worldY)
                entity->X, z, 1);
            if (floorH != (-1.0e+27f))   // 0x005e76f4
                entity->ActorInfo->FloorZ = floorH;
        } else {
            int race = (int)entity->Race;
            if (race == RACE_DWARF || (race > 0xa && race <= 0xc)) {
                float ez = entity->Z;
                ez += 1.0f;   // 0x005e780c
                entity->Z = ez;
            }
            g_pCharInfo->ZoneEnterY = g_pSelf->Y;
            g_pCharInfo->ZoneEnterX = g_pSelf->X;
            g_pCharInfo->ZoneEnterZ = g_pSelf->Z;
            g_pCharInfo->ZoneEnterHeading = g_pSelf->Heading;
            g_pEverQuest->MoveToZone(zoneId, debugMsg, zero, flags); // 0x00546081
        }
        return 1;
    }
    return 0;
}
#pragma optimize("y", on)

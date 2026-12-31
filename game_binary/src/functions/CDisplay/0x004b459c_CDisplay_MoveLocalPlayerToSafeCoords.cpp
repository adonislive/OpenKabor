
// 0x004b459c CDisplay::MoveLocalPlayerToSafeCoords

#include "CDisplay.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"
extern "C" {
    // each "extern" line below that names a data file is defined there
}



// 0x004b459c
void CDisplay::MoveLocalPlayerToSafeCoords()
{
    int zero = 0;

    g_pSelf->Y = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
    g_pSelf->X = g_ZoneInfo.SafeCoordsX;   // 0x00798970
    g_pSelf->Z = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
    g_pSelf->MovementSpeedY = 0.0f;
    g_pSelf->MovementSpeedX = 0.0f;
    g_pSelf->MovementSpeedZ = 0.0f;
    g_pSelf->MovementSpeedHeading = 0.0f;
    g_pSelf->MovementSpeedPitch = 0.0f;
    g_pSelf->MovementSpeed = 0.0f;

    g_pSelf->ActorInfo->LastCollisionType = (char)zero;
    g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)zero;
    g_pSelf->ActorInfo->CurrentSwitch = (EQSwitch*)zero;

    if (g_pCharInfo != (EQ_PC*)zero) {
        g_pCharInfo->VehicleName[0] = (char)zero;
        g_pCharInfo->ZoneEnterY = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
        g_pCharInfo->ZoneEnterX = g_ZoneInfo.SafeCoordsX;   // 0x00798970
        g_pCharInfo->ZoneEnterZ = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
    }

    float zAdj = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
    zAdj += 1.0f;   // 0x005e780c
    float floorH = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, char))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (definer takes int worldY)
        (int)g_pSelf, g_ZoneInfo.SafeCoordsY, g_ZoneInfo.SafeCoordsX,   // 0x0079896C, 0x00798970
        zAdj, 1);
    if (floorH != (-1.0e+27f)) {   // 0x005e76f4
        g_pSelf->ActorInfo->FloorZ = floorH;
    }

    g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e

    if (g_pControlledPlayer != (EQPlayer*)zero && g_pControlledPlayer != g_pSelf) {
        EQPMInfo* cActor = g_pControlledPlayer->ActorInfo;
        if ((int)(cActor)->AttachedEntity != zero || (int)(cActor)->Rider != zero) {
            g_pControlledPlayer->Y = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
            g_pControlledPlayer->X = g_ZoneInfo.SafeCoordsX;   // 0x00798970
            g_pControlledPlayer->Z = g_ZoneInfo.SafeCoordsZ;   // 0x00798974

            float zAdj2 = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
            zAdj2 += 1.0f;   // 0x005e780c
            float floorH2 = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, char))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                (int)g_pControlledPlayer, g_ZoneInfo.SafeCoordsY, g_ZoneInfo.SafeCoordsX,   // 0x0079896C, 0x00798970
                zAdj2, 1);
            if (floorH2 != (-1.0e+27f)) {   // 0x005e76f4
                g_pControlledPlayer->ActorInfo->FloorZ = floorH2;
            }

            g_pDisplay->UpdatePlayerActor(g_pControlledPlayer); // 0x004af76e
        }
    }
}

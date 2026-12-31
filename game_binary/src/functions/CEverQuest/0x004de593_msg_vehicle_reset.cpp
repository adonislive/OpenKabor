#include "EQPlayer.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "EQMisc.h"   // g_ZoneInfo
#include "CDisplay.h"
#include "EQPMInfo.h"
// 0x004de593 msg_vehicle_reset
// thiscall on CDisplay for BOTH callees (ECX=g_0x007f9510)
// Self/Controlled accessed via direct global pointer (re-read pattern)





void __cdecl msg_vehicle_reset()   // 0x004de593
{
    if ((int)g_pSelf->ActorInfo->AttachedEntity != 0) {
        g_pSelf->Y = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
        g_pSelf->X = g_ZoneInfo.SafeCoordsX;   // 0x00798970
        g_pSelf->Z = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        float zArg = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        zArg += 1.0f;   // 0x005e780c
        float h = ((g_pDisplay)->*(float (CDisplay::*)(EQPlayer*, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (definer takes int, int, float, float, char)
            g_pSelf, g_ZoneInfo.SafeCoordsY, g_ZoneInfo.SafeCoordsX,   // 0x0079896C, 0x00798970
            zArg, 1);
        if (h != (-1.0e+27f)) {   // 0x005e76f4
            g_pSelf->ActorInfo->FloorZ = h;
            g_pSelf->Z = h + g_pSelf->ModelHeightOffset;
        }
        g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
    }
    if (g_pControlledPlayer != 0 && g_pControlledPlayer != g_pSelf
        && (int)g_pControlledPlayer->ActorInfo->AttachedEntity != 0) {
        g_pControlledPlayer->Y = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
        g_pControlledPlayer->X = g_ZoneInfo.SafeCoordsX;   // 0x00798970
        g_pControlledPlayer->Z = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        float zArg2 = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
        zArg2 += 1.0f;   // 0x005e780c
        float h2 = ((g_pDisplay)->*(float (CDisplay::*)(EQPlayer*, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84; cast kept on purpose (measured): without it the code differs
            g_pControlledPlayer, g_ZoneInfo.SafeCoordsY, g_ZoneInfo.SafeCoordsX,   // 0x0079896C, 0x00798970
            zArg2, 1);
        if (h2 != (-1.0e+27f)) {   // 0x005e76f4
            g_pControlledPlayer->ActorInfo->FloorZ = h2;
            g_pControlledPlayer->Z = h2 + g_pControlledPlayer->ModelHeightOffset;
        }
        g_pDisplay->UpdatePlayerActor(g_pControlledPlayer); // 0x004af76e
    }
}

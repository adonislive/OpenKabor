#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen, strcat (the real C runtime header)
#include <stdlib.h>  // atol, atof (the real C runtime header)
// 0x004b40aa CDisplay_DoTeleport

#include "CDisplay.h"

extern "C" int  GetTPCoordsFromIndex(int, float*, float*, float*, float*, int*);  // 0x0052459f; GetTPCoordsFromIndex




#pragma optimize("y", off)

#include "EQ_Character.h"
// 0x004b40aa
bool CDisplay::DoTeleport(EQPlayer* entityTested, char* teleportString, int teleportIndex)
{
    char debugBuffer[1024];
    char teleportInfoBuffer[256];
    char headingBuf[8];
    char xCoordBuf[8];
    char zoneIdBuf[8];
    char zCoordBuf[8];
    float heading;
    char yCoordBuf[8];
    float zCoord;
    float xCoord;
    int zoneId;
    float yCoord;
    int result;
    int currentZoneId;
    _GAMEBUFFINFO* spellEffect;
    bool ok;

    zoneId = 0;
    yCoord = 0.0f;
    xCoord = 0.0f;
    zCoord = 0.0f;
    heading = 0.0f;

    if (entityTested == 0) {
        ok = false;
    } else if ((result = strlen(teleportString),  // 0x005c69d0
                debugBuffer[0] = 0, teleportInfoBuffer[0] = 0,
                entityTested != g_pSelf)) {
        if (entityTested == g_pControlledPlayer && entityTested->Race == RACE_EYE_OF_ZOMM) {
            spellEffect = g_pCharInfo->GetPCSpellAffect('C', (short*)((char*)&teleportIndex + 2)); // 0x004c69fe
            g_pCharInfo->RemovePCAffect((int)(spellEffect)); // 0x004cb0d4
        }
        ok = false;
    } else {
        if (teleportIndex < 0) {
            if (result > 9) {
                zoneIdBuf[0] = teleportString[5];
                zoneIdBuf[5] = 0;
                zoneIdBuf[1] = teleportString[6];
                zoneIdBuf[2] = teleportString[7];
                zoneIdBuf[3] = teleportString[8];
                zoneIdBuf[4] = teleportString[9];
                zoneId = atol(zoneIdBuf);  // 0x005c676b
                if (result > 0xf) {
                    yCoordBuf[0] = teleportString[0xa];
                    yCoordBuf[6] = 0;
                    yCoordBuf[1] = teleportString[0xb];
                    yCoordBuf[2] = teleportString[0xc];
                    yCoordBuf[3] = teleportString[0xd];
                    yCoordBuf[4] = teleportString[0xe];
                    yCoordBuf[5] = teleportString[0xf];
                    yCoord = (float)atof(yCoordBuf);  // 0x005c92a0
                    if (result > 0x15) {
                        xCoordBuf[0] = teleportString[0x10];
                        xCoordBuf[6] = 0;
                        xCoordBuf[1] = teleportString[0x11];
                        xCoordBuf[2] = teleportString[0x12];
                        xCoordBuf[3] = teleportString[0x13];
                        xCoordBuf[4] = teleportString[0x14];
                        xCoordBuf[5] = teleportString[0x15];
                        xCoord = (float)atof(xCoordBuf);  // 0x005c92a0
                        if (result > 0x1b) {
                            zCoordBuf[0] = teleportString[0x16];
                            zCoordBuf[6] = 0;
                            zCoordBuf[1] = teleportString[0x17];
                            zCoordBuf[2] = teleportString[0x18];
                            zCoordBuf[3] = teleportString[0x19];
                            zCoordBuf[4] = teleportString[0x1a];
                            zCoordBuf[5] = teleportString[0x1b];
                            zCoord = (float)atof(zCoordBuf);  // 0x005c92a0
                            if (result > 0x1e) {
                                headingBuf[0] = teleportString[0x1c];
                                headingBuf[3] = 0;
                                headingBuf[1] = teleportString[0x1d];
                                headingBuf[2] = teleportString[0x1e];
                                heading = (float)atof(headingBuf);  // 0x005c92a0
                            }
                        }
                    }
                }
            }
        } else {
            yCoord = (float)teleportIndex;
            zoneId = 0xff;
            strcpy(yCoordBuf, "index");  // 0x005c63c0; 0x006053d4
        }

        if (zoneId == 0xff) {
            sprintf(debugBuffer, "new teleport (index #%d, %s): ", (int)yCoord, yCoordBuf);  // 0x005c5f6c; 0x006053b4
            if (GetTPCoordsFromIndex((int)yCoord, &yCoord, &xCoord, &zCoord, &heading, &zoneId) == -1) {   // 0x0052459f
                strcat(debugBuffer, "Index does not exist in teleporter table.");  // 0x005c63d0; 0x00605388
                ok = false;
                goto Lret;
            }
        } else {
            sprintf(debugBuffer, "old teleport: zone#%d, %s", zoneId, zoneIdBuf);  // 0x005c5f6c; 0x0060536c
        }

        sprintf(teleportInfoBuffer, "Teleport found! Zone nbr = %ld XYZ = %1.1f, %1.1f, %1.1f HD = %1.0f",  // 0x005c5f6c; 0x00605328
                     zoneId, yCoord, xCoord, zCoord, heading);
        strcat(debugBuffer, teleportInfoBuffer);  // 0x005c63d0

        if ((int)entityTested->ZoneId == 0x22 && zoneId == 0xa) {
            xCoord = (entityTested->X = entityTested->X - 1044.0f);
            goto Lmerge;
        }
        if ((int)entityTested->ZoneId == 0xa && zoneId == 0x22) {
            xCoord = (entityTested->X = entityTested->X + 1044.0f);
            goto Lmerge;
        }
        if ((int)entityTested->ZoneId == 3 && zoneId == 4) {
            zCoord = (entityTested->Z = entityTested->Z + 2.0f);
            goto Lmerge;
        }
        if ((int)entityTested->ZoneId == 2 && zoneId == 4) {
            yCoord = yCoord + 10.0f;
        }
Lmerge:
        ok = DoTeleportB(entityTested, zoneId, yCoord, xCoord, zCoord, heading, debugBuffer, 0) != 0;   // 0x004b43e1
    }
Lret:
    return ok;
}

#include <string.h>  // strcpy, strlen, strncmp (the real C runtime header)
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dGetZonesContainingWorldXYZPosition, t3dGetZoneUserData




// 0x004b3eeb
char CDisplay::GetEnvironment(float posX, float posY, float posZ, int* isTerrainPortal)
{
    char zoneTag[256];
    float pos[3];

    pos[0] = posX;
    pos[1] = posY;
    pos[2] = posZ;
    unsigned int zoneIndex = 0;
    if (isTerrainPortal != 0)
        *isTerrainPortal = 0;

    unsigned int result = t3dGetZonesContainingWorldXYZPosition(World, pos, ZoneList);   // 0x007f9a54
    if (result == 0xffff3d3e)
        return 0;

    while (zoneIndex < ZoneList->Count) {
        int* arr = ZoneList->List;
        if (arr != 0) {
            char* userData = (char*)t3dGetZoneUserData(arr[zoneIndex]);   // 0x007f9a58
            _imp__t3dGetObjectTag(ZoneList->List[zoneIndex], zoneTag);   // 0x007f9a20
            if (strlen(zoneTag) < 0x14 && userData != 0)  // 0x005c69d0
                strcpy(zoneTag, userData);  // 0x005c63c0
            if (isTerrainPortal != 0 && zoneTag[3] == 'T' && zoneTag[4] == 'P')
                *isTerrainPortal = 1;
            if (strncmp(zoneTag, "DR", 2) == 0)  // 0x005c87b0; 0x00605324
                break;
            if (strncmp(zoneTag, "WT", 2) == 0)  // 0x005c87b0; 0x00605320
                return 5;
            if (strncmp(zoneTag, (char*)"LA", 2) == 0)  // 0x005c87b0; 0x0060531c
                return 7;
            if (strncmp(zoneTag, (char*)"SL", 2) == 0)  // 0x005c87b0; 0x00605318
                return 6;
            if (strncmp(zoneTag, (char*)"VW", 2) == 0)  // 0x005c87b0; 0x00605314
                return 8;
            if (strncmp(zoneTag, (char*)"W2", 2) == 0)  // 0x005c87b0; 0x00605310
                return 9;
            if (strncmp(zoneTag, (char*)"W3", 2) == 0)  // 0x005c87b0; 0x0060530c
                return 10;
        }
        zoneIndex++;
    }

    return 0;
}

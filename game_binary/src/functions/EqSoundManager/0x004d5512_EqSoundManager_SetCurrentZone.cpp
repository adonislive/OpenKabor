#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, _stricmp (the real C runtime header)
struct ZoneEnvironment { char zoneName[32]; int value1; int value2; int value3; };   // name chosen for this project (not attested); field names chosen for this project
extern ZoneEnvironment g_0x00607538[];   // 0x00607538: the zone environment table, 127 records up to 0x00608b0c (Mac: g_zoneEnvironments); defined in EqSoundManager_data.cpp

// 0x004d5512 EqSoundManager_SetCurrentZone

extern "C" {
}

#include "EqSoundManager.h"
void EqSoundManager::SetCurrentZone(char *name)   // 0x004d5512
{
    char emtPath[256];
    char xmiPath[256];
    if (Disabled)
        return;
    if (name != 0 && _stricmp(name, ZoneName) == 0)  // 0x005ca3d0
        return;
    ReleaseZoneSpecificWaves(); // 0x004d5ff2
    ReleaseZoneSpecificEmitters(); // 0x004d6031
    ReleaseZoneSpecificMidi(); // 0x004d5fbb
    OldMp3ClearSelections(); // 0x004d62da
    ZoneName[0] = 0;
    char *zoneStr = ZoneName;
    EnvHigh = 2;
    EnvLow = 0xC;
    EnvOutside = 0x13;
    if (name != 0) {
        strcpy(zoneStr, name);  // 0x005c63c0
        sprintf(xmiPath, "%s.xmi", zoneStr);  // 0x005c5f6c; 0x00608c14
        ZoneMidiAsset = GetAsset(xmiPath); // 0x004d5ea6
        sprintf(emtPath, "%s.emt", zoneStr);  // 0x005c5f6c; 0x00608c0c
        if (!EmitterLoad(emtPath)) { // 0x004d646a
            LoadOldEmitters(); // 0x004d58aa
        }
        char *origName = name;
        int j = 0;
        zoneStr = (char *)g_0x00607538;
        while ((unsigned int)zoneStr < (unsigned int)"snd14.pfs") {   // 0x00608b0c
            if (_stricmp(zoneStr, origName) == 0) {  // 0x005ca3d0
                EnvHigh = g_0x00607538[j].value2;   // 0x0060755c
                EnvLow = g_0x00607538[j].value3;   // 0x00607560
                EnvOutside = g_0x00607538[j].value1;   // 0x00607558
                break;
            }
            j++;
            zoneStr += 0x2C;
        }
    }
    EnvState = 0;
    TimeOfDay = 0;
}

/* 0x10029e30 t3dTranslateZonesToRegionEnvironmentFlags: marks the regions of each zone whose tag or user data begins with WT (water, flag
   0x80000000), LA (lava, 0x40000000) or SL (slime, 0x20000000). When both do, the tag decides. Flags that a region has already stay.
   Always 0. eqgame calls it once it has loaded a world (CDisplay::StartWorldDisplay). */
#include <string.h>
#include "Zoneapi.h"

int __cdecl t3dTranslateZonesToRegionEnvironmentFlags(T3D_WORLD* world)   /* 0x10029e30 */
{
    unsigned int i, j;

    for (i = 0; i < world->maxZones; i++) {
        Zone* zone = (Zone*)world->zoneList[i];

        if ((unsigned int)zone > world->maxZones) {
            const char* userData = zone->userData;
            const char* tag = zone->tag;
            unsigned int flags = 0;

            if (userData) {
                if (!strncmp(userData, "WT", 2))
                    flags = 0x80000000;
                else if (!strncmp(userData, "SL", 2))
                    flags = 0x20000000;
                else if (!strncmp(userData, "LA", 2))
                    flags = 0x40000000;
            }
            if (tag) {
                if (!strncmp(tag, "WT", 2))
                    flags = 0x80000000;
                else if (!strncmp(tag, "SL", 2))
                    flags = 0x20000000;
                else if (!strncmp(tag, "LA", 2))
                    flags = 0x40000000;
            }
            if (flags) {
                for (j = 0; j < zone->regions.numReferences; j++)
                    ((T3D_REGION*)zone->regions.references[j])->flags |= flags;
            }
        }
    }
    return 0;
}

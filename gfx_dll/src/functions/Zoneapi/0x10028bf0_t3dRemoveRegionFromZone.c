/* 0x10028bf0 t3dRemoveRegionFromZone: takes a region out of a zone, and the zone out of the region's list. Always 0, also when it was not
   in it. */
#include "Zoneapi.h"

int __cdecl t3dRemoveRegionFromZone(T3D_WORLD* world, T3D_REGION* region, Zone* zone)   /* 0x10028bf0 */
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    ReferenceList* regions;
    ReferenceList* zones;
    int position;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        zones = &contents->zones;
        regions = &zone->regions;
        if (t3dFindReferenceInSortedList(zone, zones, &position) == 1) {
            if (t3dRemoveElementFromReferenceList(position, zones) == -49858)
                break;
        }
        if (t3dFindReferenceInSortedList(region, regions, &position) == 1)
            t3dRemoveElementFromReferenceList(position, regions);
        break;
    }
    return 0;
}

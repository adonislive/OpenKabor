/* 0x10028b80 t3dAddRegionToZone: puts a region into a zone: each has the other in its list then. Nothing happens when it is in it
   already, or for a sky region, which has no such list. The DLL's own mistake: it gives 0 also when one of
   the two lists can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dAddRegionToZone(T3D_WORLD* world, T3D_REGION* region, Zone* zone)   /* 0x10028b80 */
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
        if (!t3dFindReferenceInSortedList(zone, zones, &position)) {
            if (t3dInsertReferenceIntoList(zone, zones, position))
                break;
        }
        if (!t3dFindReferenceInSortedList(region, regions, &position))
            t3dInsertReferenceIntoList(region, regions, position);
        break;
    }
    return 0;
}

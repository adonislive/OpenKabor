/* 0x10028d70 t3dGetZonesContainingRegion: fills list with the zones a region is in. Gives 0, or -49858 for a sky region and when list
   can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetZonesContainingRegion(T3D_WORLD* world, T3D_REGION* region, ReferenceList* list)   /* 0x10028d70 */
{
    T3D_REGIONDYNAMICINFO* contents;
    int result = 0;
    void** zone;
    void** end;

    t3dClearReferenceList(list);
    contents = region->dynamicInfo;
    switch (contents->type) {
    case 0x27:
    case 0x29:
        for (zone = contents->zones.references, end = zone + contents->zones.numReferences; zone < end; zone++) {
            if (t3dAddReferenceToList(*zone, list)) {
                result = -49858;
                break;
            }
        }
        break;
    default:
        result = -49858;
        break;
    }
    return result;
}

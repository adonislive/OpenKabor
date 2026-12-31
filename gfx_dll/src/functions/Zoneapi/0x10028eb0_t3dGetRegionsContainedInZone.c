/* 0x10028eb0 t3dGetRegionsContainedInZone: fills list with a zone's regions. Gives 0, or -49858 when list can't grow because memory is
   short. */
#include "Zoneapi.h"

int __cdecl t3dGetRegionsContainedInZone(T3D_WORLD* world, Zone* zone, ReferenceList* list)   /* 0x10028eb0 */
{
    int result = 0;
    void** region;
    void** end;

    t3dClearReferenceList(list);
    for (region = zone->regions.references, end = region + zone->regions.numReferences; region < end; region++) {
        if (t3dAddReferenceToList(*region, list)) {
            result = -49858;
            break;
        }
    }
    return result;
}

/* 0x100291d0 t3dGetActorsTouchingZone: fills list with the actors who are in one of a zone's regions or touch one, each once. Gives 0, or
   -49858 when list can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetActorsTouchingZone(T3D_WORLD* world, Zone* zone, ReferenceList* list)   /* 0x100291d0 */
{
    int result = 0;
    T3D_REGION** regions;
    T3D_REGION** regionsEnd;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    unsigned int* numbers;
    unsigned int* end;
    void* actor;
    int position;

    t3dClearReferenceList(list);
    for (regions = (T3D_REGION**)zone->regions.references, regionsEnd = regions + zone->regions.numReferences; regions < regionsEnd; regions++) {
        region = *regions;
        contents = region->dynamicInfo;
        for (numbers = contents->actorNumbers, end = numbers + contents->numActors; numbers < end; numbers++) {
            actor = world->actorInstanceList[*numbers];
            if (t3dFindReferenceInSortedList(actor, list, &position) != 1) {
                if (t3dInsertReferenceIntoList(actor, list, position)) {
                    result = -49858;
                    goto done;
                }
            }
        }
    }
done:
    return result;
}

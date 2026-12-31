/* 0x10028f00 t3dGetActorsPositionedInZone: fills list with the actors who are in one of a zone's regions. It goes through all of the
   world's actors, without those that stand for a definition; what is not above maxActorInstances is a free place of the list and no
   actor. Gives 0, or -49858 when list can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetActorsPositionedInZone(T3D_WORLD* world, Zone* zone, ReferenceList* list)   /* 0x10028f00 */
{
    int result = 0;
    ReferenceList* regions = &zone->regions;
    T3D_ACTORINSTANCE** actors;
    T3D_ACTORINSTANCE** end;
    T3D_ACTORINSTANCE* actor;
    T3D_REGION* region;
    int position;

    t3dClearReferenceList(list);
    for (actors = (T3D_ACTORINSTANCE**)world->actorInstanceList, end = actors + world->maxActorInstances; actors < end; actors++) {
        actor = *actors;
        if ((unsigned int)actor > world->maxActorInstances && actor->definition->defaultInstance != actor) {
            region = WORLD_REGION(world, actor->location.regionNumber);
            if (t3dFindReferenceInSortedList(region, regions, &position) == 1) {
                if (t3dAddReferenceToList(actor, list)) {
                    result = -49858;
                    break;
                }
            }
        }
    }
    return result;
}

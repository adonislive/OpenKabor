/* 0x10028fa0 t3dSendMessageToActorsPositionedInZone: calls the callback of each actor who is in one of a zone's regions with a message.
   The actors are gathered first, as in t3dGetActorsPositionedInZone 0x10028f00, so a callback may move them. Gives 0, or -49858 when the
   list for that can't grow because memory is short; then nobody got the message. */
#include "Zoneapi.h"

int __cdecl t3dSendMessageToActorsPositionedInZone(T3D_WORLD* world, Zone* zone, T3D_DATATYPE* message)   /* 0x10028fa0 */
{
    int result = 0;
    ReferenceList* list = &world->zoneReferenceList;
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
                if (t3dAddReferenceToList(actor, list))
                    goto failed;
            }
        }
    }
    for (actors = (T3D_ACTORINSTANCE**)list->references, end = actors + list->numReferences; actors < end; actors++) {
        actor = *actors;
        t3dSendMessageToActor(world, actor, message);
    }
done:
    return result;
failed:
    result = -49858;
    goto done;
}

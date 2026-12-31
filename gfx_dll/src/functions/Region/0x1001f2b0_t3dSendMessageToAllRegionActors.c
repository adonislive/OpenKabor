/* 0x1001f2b0 t3dSendMessageToAllRegionActors: calls the callback of each actor that touches a region with a message. Gives how many they
   were, -1 for a sky region, which has no actors. The callbacks must not move an actor into the region or out of it: its list is gone
   through as it is, where the zone functions make a copy first (t3dSendMessageToActorsTouchingZone 0x10029280). */
#include "Region.h"

int __cdecl t3dSendMessageToAllRegionActors(T3D_WORLD* world, T3D_REGION* region, T3D_DATATYPE* message)   /* 0x1001f2b0 */
{
    int count = 0;
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    unsigned int *number, *end;
    T3D_ACTORINSTANCE* actor;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        for (number = contents->actorNumbers, end = number + contents->numActors; number < end; number++) {
            actor = ((T3D_ACTORINSTANCE**)world->actorInstanceList)[*number];
            actor->definition->callback(message, world, actor);
            count++;
        }
        break;
    default:
        count = -1;
        break;
    }
    return count;
}

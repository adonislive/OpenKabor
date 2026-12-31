/* 0x10029280 t3dSendMessageToActorsTouchingZone: calls the callback of each actor who is in one of a zone's regions or touches one with a
   message. The actors are gathered first, so a callback may move them. Gives 0, or -49858 when the list for that can't grow because
   memory is short; then nobody got the message. */
#include "Zoneapi.h"

int __cdecl t3dGetActorsTouchingZone(T3D_WORLD* world, Zone* zone, ReferenceList* list);   /* 0x100291d0 */

int __cdecl t3dSendMessageToActorsTouchingZone(T3D_WORLD* world, Zone* zone, T3D_DATATYPE* message)   /* 0x10029280 */
{
    ReferenceList* list = &world->zoneReferenceList;
    int result = 0;
    T3D_ACTORINSTANCE** actors;
    T3D_ACTORINSTANCE** end;
    T3D_ACTORINSTANCE* actor;

    if (t3dGetActorsTouchingZone(world, zone, list)) {
        result = -49858;
    } else {
        for (actors = (T3D_ACTORINSTANCE**)list->references, end = actors + list->numReferences; actors < end; actors++) {
            actor = *actors;
            t3dSendMessageToActor(world, actor, message);
        }
    }
    return result;
}

/* 0x10025c90 t3dExecuteWorldActiveAIs: calls the callbacks of the actors, and of the world itself, that are to be called at
   intervals and whose time has come. Regions and zones can be among the active AIs too, but nothing is called for them. Gives 1. */
#include "Object.h"
#include "Zoneapi.h"

extern T3D_DATATYPE nActiveAIMessage;           /* 0x100db378: the message: 0x3f */

int __cdecl t3dExecuteWorldActiveAIs(T3D_WORLD* world)   /* 0x10025c90 */
{
    ActiveAI* ai = world->firstActiveAI;

    while (ai) {
        world->nextActiveAI = ai->next;
        if (world->time >= ai->nextUpdateTime) {
            if (ai->object) {
                switch (ai->object->type) {
                case 0x18:
                    ((T3D_ACTORINSTANCE*)ai->object)->definition->callback(&nActiveAIMessage, world, ai->object);   /* 0x100db378 */
                    break;
                case 0x3a:
                    ((T3D_WORLD*)ai->object)->callback(&nActiveAIMessage, world, ai->object);   /* 0x100db378 */
                    break;
                }
            }
            ai->nextUpdateTime = ai->updateInterval + world->time;
        }
        ai = world->nextActiveAI;
    }
    return 1;
}

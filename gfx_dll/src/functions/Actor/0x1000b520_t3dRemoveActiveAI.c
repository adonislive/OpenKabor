/* 0x1000b520 _t3dRemoveActiveAI (named as in the Mac and PPC clients, removeObjectFromActiveList here before): takes an object's AI
   out of the active AIs; its place is the next free one. The object must have an active AI, the callers check that. Gives 0. The DLL's
   own mistake: the place keeps its interval and the time of its next call, so the next object that gets it starts with those. */
#include "Actor.h"

int __cdecl _t3dRemoveActiveAI(T3D_WORLD* world, T3D_OBJECT* object)   /* 0x1000b520 */
{
    ActiveAI* node;

    switch (object->type) {
    case 0x18:
        node = ((T3D_ACTORINSTANCE*)object)->activeAI;
        ((T3D_ACTORINSTANCE*)object)->activeAI = 0;
        break;
    case 0x19:
        node = ((T3D_REGION*)object)->activeAI;
        ((T3D_REGION*)object)->activeAI = 0;
        break;
    case 0x44:
        node = ((Zone*)object)->activeAI;
        ((Zone*)object)->activeAI = 0;
        break;
    case 0x3a:
        node = ((T3D_WORLD*)object)->activeAI;
        ((T3D_WORLD*)object)->activeAI = 0;
        break;
    }
    if (world->firstActiveAI == node)
        world->firstActiveAI = node->next;
    else
        node->previous->next = node->next;
    if (world->lastActiveAI == node)
        world->lastActiveAI = node->previous;
    else
        node->next->previous = node->previous;
    if (world->nextActiveAI == node)
        world->nextActiveAI = node->next;
    node->next = world->freeActiveAI;
    node->previous = 0;
    node->object = 0;
    world->freeActiveAI = node;
    world->numActiveAIs--;
    return 0;
}

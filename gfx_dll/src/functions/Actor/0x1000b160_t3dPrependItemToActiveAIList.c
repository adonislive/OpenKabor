/* 0x1000b160 _t3dPrependItemToActiveAIList (the name is ours, after the clients' _t3dAppendItemToActiveAIList; addActorToAIFreeList here
   before): puts the AI of an actor, a region, a zone or the world at the start of the active AIs. Always gives 0: _t3dGrowAIList
   0x1000b6f0, whose answer it passes on, never fails. */
#include "Actor.h"

int __cdecl _t3dPrependItemToActiveAIList(T3D_WORLD* world, T3D_OBJECT* object)   /* 0x1000b160 */
{
    int result = 0;
    ActiveAI* node;

    if (!world->freeActiveAI->next)
        result = _t3dGrowAIList(world);
    if (!result) {
        node = world->freeActiveAI;
        world->freeActiveAI = node->next;
        node->previous = 0;
        node->next = world->firstActiveAI;
        if (!world->firstActiveAI)
            world->lastActiveAI = node;
        else
            world->firstActiveAI->previous = node;
        world->firstActiveAI = node;
        node->object = object;
        switch (object->type) {
        case 0x18:
            ((T3D_ACTORINSTANCE*)object)->activeAI = node;
            break;
        case 0x19:
            ((T3D_REGION*)object)->activeAI = node;
            break;
        case 0x44:
            ((Zone*)object)->activeAI = node;
            break;
        case 0x3a:
            ((T3D_WORLD*)object)->activeAI = node;
            break;
        }
        world->numActiveAIs++;
    }
    return result;
}

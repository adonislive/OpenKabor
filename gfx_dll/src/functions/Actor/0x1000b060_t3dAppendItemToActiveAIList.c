/* 0x1000b060 _t3dAppendItemToActiveAIList (named as in the Mac and PPC clients, addActorToAIQueue here before): puts the AI of an
   actor, a region, a zone or the world at the end of the active AIs. Always gives 0: _t3dGrowAIList 0x1000b6f0, whose answer it
   passes on, never fails. */
#include "Actor.h"

int __cdecl _t3dAppendItemToActiveAIList(T3D_WORLD* world, T3D_OBJECT* object)   /* 0x1000b060 */
{
    int result = 0;
    ActiveAI* node;

    if (!world->freeActiveAI->next)
        result = _t3dGrowAIList(world);
    if (!result) {
        node = world->freeActiveAI;
        world->freeActiveAI = node->next;
        node->previous = world->lastActiveAI;
        node->next = 0;
        if (!world->lastActiveAI)
            world->firstActiveAI = node;
        else
            world->lastActiveAI->next = node;
        world->lastActiveAI = node;
        if (!world->nextActiveAI)
            world->nextActiveAI = node;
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

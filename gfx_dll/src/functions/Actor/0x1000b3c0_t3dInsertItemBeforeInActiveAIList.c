/* 0x1000b3c0 _t3dInsertItemBeforeInActiveAIList (the name is ours, after the clients' _t3dAppendItemToActiveAIList;
   addActorToAILinkedListBefore here before): puts an object's AI right before the AI of another object, which must be active. Always
   gives 0: _t3dGrowAIList 0x1000b6f0, whose answer it passes on, never fails.
   The DLL's own mistake: when that other one is the first, the world's firstActiveAI still names it afterwards, so going through the list
   from the start misses the new one. */
#include "Actor.h"

int __cdecl _t3dInsertItemBeforeInActiveAIList(T3D_WORLD* world, T3D_OBJECT* other, T3D_OBJECT* object)   /* 0x1000b3c0 */
{
    int result = 0;
    ActiveAI* node;
    ActiveAI* before;

    if (!world->freeActiveAI->next)
        result = _t3dGrowAIList(world);
    node = world->freeActiveAI;
    world->freeActiveAI = node->next;
    node->object = object;
    switch (other->type) {
    case 0x18:
        before = ((T3D_ACTORINSTANCE*)other)->activeAI;
        break;
    case 0x19:
        before = ((T3D_REGION*)other)->activeAI;
        break;
    case 0x44:
        before = ((Zone*)other)->activeAI;
        break;
    case 0x3a:
        before = ((T3D_WORLD*)other)->activeAI;
        break;
    }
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
    node->previous = before->previous;
    node->next = before;
    before->previous = node;
    if (world->firstActiveAI == before)
        world->firstActiveAI = before;
    else
        node->previous->next = node;
    if (world->nextActiveAI == before)
        world->nextActiveAI = node;
    world->numActiveAIs++;
    return result;
}

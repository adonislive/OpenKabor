/* 0x1000b250 _t3dInsertItemAfterInActiveAIList (the name is ours, after the clients' _t3dAppendItemToActiveAIList; addActorToAILinkedList
   here before): puts an object's AI right after the AI of another object, which must be active. Always gives 0: _t3dGrowAIList
   0x1000b6f0, whose answer it passes on, never fails. */
#include "Actor.h"

int __cdecl _t3dInsertItemAfterInActiveAIList(T3D_WORLD* world, T3D_OBJECT* other, T3D_OBJECT* object)   /* 0x1000b250 */
{
    int result = 0;
    ActiveAI* node;
    ActiveAI* after;

    if (!world->freeActiveAI->next)
        result = _t3dGrowAIList(world);
    node = world->freeActiveAI;
    world->freeActiveAI = node->next;
    node->object = object;
    switch (other->type) {
    case 0x18:
        after = ((T3D_ACTORINSTANCE*)other)->activeAI;
        break;
    case 0x19:
        after = ((T3D_REGION*)other)->activeAI;
        break;
    case 0x44:
        after = ((Zone*)other)->activeAI;
        break;
    case 0x3a:
        after = ((T3D_WORLD*)other)->activeAI;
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
    node->previous = after;
    node->next = after->next;
    after->next = node;
    if (world->lastActiveAI == after)
        world->lastActiveAI = node;
    else
        node->next->previous = node;
    if (world->nextActiveAI == node->next)
        world->nextActiveAI = node;
    world->numActiveAIs++;
    return result;
}

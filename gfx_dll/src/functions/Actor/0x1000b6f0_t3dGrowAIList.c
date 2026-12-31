/* 0x1000b6f0 _t3dGrowAIList (named as in the PPC client, allocateAINodePool here before): makes 512 more free places for active AIs,
   for when only one is left. That one is not used for an AI any more: it links to the new ones, and _t3dDestroyActiveAIList 0x1000b620
   finds them by it. Always gives 0: -49855 would be for no memory, but t3dAllocateMemory 0x10081140 ends the program then. */
#include "Actor.h"

int __cdecl _t3dGrowAIList(T3D_WORLD* world)   /* 0x1000b6f0 */
{
    ActiveAI* block;
    int i;
    int result = 0;

    world->freeActiveAI->next = (ActiveAI*)t3dAllocateMemory(512 * sizeof(ActiveAI));
    block = world->freeActiveAI->next;
    if (!block)
        result = -49855;
    else {
        for (i = 0; i < 511; i++) {
            block[i].next = &block[i + 1];
            block[i].updateInterval = 0;
            block[i].nextUpdateTime = 0;
        }
        block[511].next = 0;
        block[511].updateInterval = 0;
        block[511].nextUpdateTime = 0;
        world->freeActiveAI = block;
    }
    return result;
}

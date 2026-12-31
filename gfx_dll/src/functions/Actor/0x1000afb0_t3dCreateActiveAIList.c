/* 0x1000afb0 _t3dCreateActiveAIList (named as in the Mac and PPC clients, initializeWorldMemoryPool here before): makes the world's
   first 512 places for active AIs, all free. Gives 0, or -49759 when the world has places already. -49855 would be for no memory, but
   t3dAllocateMemory 0x10081140 ends the program then. The last place of each 512 is kept back: it links to the next 512
   (_t3dGrowAIList 0x1000b6f0). */
#include "Actor.h"

int __cdecl _t3dCreateActiveAIList(T3D_WORLD* world)   /* 0x1000afb0 */
{
    int result = 0;
    int i;
    int n;

    if (world->activeAIMemory)
        result = -49759;
    else {
    world->activeAIMemory = (ActiveAI*)t3dAllocateMemory(512 * sizeof(ActiveAI));
    if (!world->activeAIMemory)
        result = -49855;
    else {
    for (i = 0, n = 511; n; i++, n--) {
        world->activeAIMemory[i].next = &world->activeAIMemory[i + 1];
        world->activeAIMemory[i].updateInterval = 0;
        world->activeAIMemory[i].nextUpdateTime = 0;
    }
    world->activeAIMemory[511].next = 0;
    world->activeAIMemory[511].updateInterval = 0;
    world->activeAIMemory[511].nextUpdateTime = 0;
    world->firstActiveAI = 0;
    world->lastActiveAI = 0;
    world->nextActiveAI = 0;
    world->freeActiveAI = world->activeAIMemory;
    }
    }
    return result;
}

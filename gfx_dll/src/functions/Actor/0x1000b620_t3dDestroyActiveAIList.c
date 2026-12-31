/* 0x1000b620 _t3dDestroyActiveAIList (named as in the Mac and PPC clients, cleanupWorldObjects here before): frees the places of the
   active AIs, 512 at a time; the objects that had one are no longer active. Gives 0. */
#include "Actor.h"

int __cdecl _t3dDestroyActiveAIList(T3D_WORLD* world)   /* 0x1000b620 */
{
    short last = 0;
    ActiveAI* block = world->activeAIMemory;
    ActiveAI* next;
    int i;

    do {
        if (block[511].next)
            next = block[511].next;
        else
            last = 1;
        for (i = 0; i < 511; i++) {
            T3D_OBJECT* object = block[i].object;

            if (object) {
                switch (object->type) {
                case 0x18:
                    ((T3D_ACTORINSTANCE*)object)->activeAI = 0;
                    break;
                case 0x19:
                    ((T3D_REGION*)object)->activeAI = 0;
                    break;
                case 0x44:
                    ((Zone*)object)->activeAI = 0;
                    break;
                case 0x3a:
                    ((T3D_WORLD*)object)->activeAI = 0;
                    break;
                }
            }
        }
        free(block);
        block = next;
    } while (!last);
    return 0;
}

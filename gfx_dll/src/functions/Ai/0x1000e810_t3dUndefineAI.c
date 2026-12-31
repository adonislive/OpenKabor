/* 0x1000e810 t3dUndefineAI: takes an AI out of the world's dictionary and list and frees it. The actor definitions that took its callback
   keep that. Gives 0. */
#include "Ai.h"

int __cdecl t3dUndefineAI(T3D_WORLD* world, AI* ai)   /* 0x1000e810 */
{
    int result;

    if (ai->flags & 1)
        t3dRemoveEntryFromDictionary(world, ai->tag);
    result = _t3dRemoveItemFromList(world, ai);
    if (ai->tag)
        t3dFreeMemory(ai->tag);
    t3dFreeMemory(ai);
    return result;
}

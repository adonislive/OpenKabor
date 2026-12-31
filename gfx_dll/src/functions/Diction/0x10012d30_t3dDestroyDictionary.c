/* 0x10012d30 t3dDestroyDictionary: frees the world's dictionary, if it has one; the objects keep their flag 1, which says they are in
   it. Gives 0. */
#include "Diction.h"

int __cdecl t3dDestroyDictionary(T3D_WORLD* world)   /* 0x10012d30 */
{
    T3D_DICTIONARY* dictionary = (T3D_DICTIONARY*)world->dictionary;
    int i;

    if (dictionary) {
        for (i = 0; i < 0x2000; i++)
            if (dictionary->blocks[i].entries)
                t3dFreeMemory(dictionary->blocks[i].entries);
        t3dFreeMemory(dictionary);
        world->dictionary = 0;
    }
    return 0;
}

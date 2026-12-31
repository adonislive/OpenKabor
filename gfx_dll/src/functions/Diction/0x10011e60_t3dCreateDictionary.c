/* 0x10011e60 t3dCreateDictionary: gives the world an empty dictionary. Gives 0, or -1 if it has one already. The -2 for missing memory
   never comes: t3dAllocateMemory 0x10081140 ends the program instead. */
#include "Diction.h"

int __cdecl t3dCreateDictionary(T3D_WORLD* world)   /* 0x10011e60 */
{
    T3D_DICTIONARY* dictionary;
    int result = 0;

    if (world->dictionary)
        result = -1;
    else {
        dictionary = (T3D_DICTIONARY*)t3dAllocateMemory(sizeof(T3D_DICTIONARY));
        if (!dictionary)
            result = -2;
        else {
            dictionary->numEntries = 0;
            dictionary->firstBlock = 0;
            memset(dictionary->buckets, 0, sizeof(dictionary->buckets));
            memset(dictionary->blocks, 0, sizeof(dictionary->blocks));
            world->dictionary = dictionary;
        }
    }
    return result;
}

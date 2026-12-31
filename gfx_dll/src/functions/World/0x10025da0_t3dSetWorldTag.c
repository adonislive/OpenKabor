/* 0x10025da0 t3dSetWorldTag: gives a world a tag (a name) in place of the one it has. Gives 0. */
#include "World.h"

#include <string.h>

void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

int __cdecl t3dSetWorldTag(T3D_WORLD* world, const char* tag)   /* 0x10025da0 */
{
    int result = 0;

    if (world->tag)
        t3dFreeMemory(world->tag);
    world->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
    if (!world->tag)
        result = -49855;
    else
        strcpy(world->tag, tag);
    return result;
}

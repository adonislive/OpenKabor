/* 0x10025fb0 t3dSetWorldDefaultPaletteFileName: sets the name of a world's default palette file; 0: none. Gives 0. */
#include "World.h"

#include <string.h>

void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

int __cdecl t3dSetWorldDefaultPaletteFileName(T3D_WORLD* world, const char* name)   /* 0x10025fb0 */
{
    int result = 0;

    if (world->defaultPaletteFileName)
        t3dFreeMemory(world->defaultPaletteFileName);
    if (name) {
        world->defaultPaletteFileName = (char*)t3dAllocateMemory(strlen(name) + 1);
        if (!world->defaultPaletteFileName)
            result = -49858;
        else
            strcpy(world->defaultPaletteFileName, name);
    } else {
        world->defaultPaletteFileName = 0;
    }
    return result;
}

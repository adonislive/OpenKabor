/* 0x10025f70 t3dGetWorldDefaultPaletteFileName: copies the name of a world's default palette file to name, an empty one if there is
   none. Gives 0. */
#include "World.h"

#include <string.h>

int __cdecl t3dGetWorldDefaultPaletteFileName(T3D_WORLD* world, char* name)   /* 0x10025f70 */
{
    if (!world->defaultPaletteFileName) {
        name[0] = 0;
        return 0;
    }
    strcpy(name, world->defaultPaletteFileName);
    return 0;
}

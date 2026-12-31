/* 0x10025f50 t3dGetWorldDefaultPaletteFileNameLength: how long the name of a world's default palette file is, without the 0 at
   the end; the world must have one. */
#include "World.h"

#include <string.h>

int __cdecl t3dGetWorldDefaultPaletteFileNameLength(T3D_WORLD* world)   /* 0x10025f50 */
{
    return strlen(world->defaultPaletteFileName);
}

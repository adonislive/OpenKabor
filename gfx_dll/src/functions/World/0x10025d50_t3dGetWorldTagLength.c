/* 0x10025d50 t3dGetWorldTagLength: how long a world's tag (its name) is, without the 0 at the end; the world must have one. */
#include "World.h"

#include <string.h>

int __cdecl t3dGetWorldTagLength(T3D_WORLD* world)   /* 0x10025d50 */
{
    return strlen(world->tag);
}

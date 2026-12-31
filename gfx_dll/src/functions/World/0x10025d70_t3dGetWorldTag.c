/* 0x10025d70 t3dGetWorldTag: copies a world's tag (its name) to tag; the world must have one. Gives 0. */
#include "World.h"

#include <string.h>

int __cdecl t3dGetWorldTag(T3D_WORLD* world, char* tag)   /* 0x10025d70 */
{
    strcpy(tag, world->tag);
    return 0;
}

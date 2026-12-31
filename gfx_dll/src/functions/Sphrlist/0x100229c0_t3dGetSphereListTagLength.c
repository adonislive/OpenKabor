/* 0x100229c0 t3dGetSphereListTagLength: how many letters a sphere list's tag has, 0 without a tag. t3dGetSimpleSpriteDefinitionTagLength
   has the same code; the linker kept one copy. */
#include "Sphrlist.h"

#include <string.h>

unsigned int __cdecl t3dGetSphereListTagLength(T3D_SPHERELISTINSTANCE* list)   /* 0x100229c0 */
{
    if (!list->tag)
        return 0;
    return strlen(list->tag);
}

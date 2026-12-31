/* 0x10018cc0 t3dIsHierarchicalSpriteValid: 1 for a hierarchical sprite (type 0x14) with a definition (type 0x13), else 0, also for a
   null pointer. */
#include "Hsprite.h"

int __cdecl t3dIsHierarchicalSpriteValid(T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10018cc0 */
{
    if (!sprite)
        return 0;
    if (sprite->type != 0x14)
        return 0;
    if (!sprite->definition)
        return 0;
    return sprite->definition->type == 0x13;
}

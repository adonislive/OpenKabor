/* 0x10011c90 t3dIsCompositeSpriteValid: 1 for a composite sprite (type 0x12) with a definition (type 0x11), else 0, also for a null
   pointer. */
#include "Csprite.h"

int __cdecl t3dIsCompositeSpriteValid(CompositeSprite* sprite)   /* 0x10011c90 */
{
    int result = 1;

    if (!sprite || !sprite->definition || sprite->definition->type != 0x11 || sprite->type != 0x12)
        result = 0;
    return result;
}

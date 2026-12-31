/* 0x10022c40 t3dIsSimpleSpriteValid: 1 for a simple sprite (type 6) with a definition (type 5), else 0, also for a null pointer. */
#include "Ssprite.h"

int __cdecl t3dIsSimpleSpriteValid(SimpleSprite* sprite)   /* 0x10022c40 */
{
    int result = 1;

    if (!sprite || !sprite->definition || sprite->definition->type != 5 || sprite->type != 6)
        result = 0;
    return result;
}

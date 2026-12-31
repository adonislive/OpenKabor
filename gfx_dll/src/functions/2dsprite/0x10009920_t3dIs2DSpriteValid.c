/* 0x10009920 t3dIs2DSpriteValid: 1 for a 2D sprite (type 0x0a) with a definition (type 9), else 0, also for a null pointer. */
#include "2dsprite.h"

int __cdecl t3dIs2DSpriteValid(Sprite2D* sprite)   /* 0x10009920 */
{
    int result = 1;

    if (!sprite || !sprite->definition || sprite->definition->type != 9 || sprite->type != 0xa)
        result = 0;
    return result;
}

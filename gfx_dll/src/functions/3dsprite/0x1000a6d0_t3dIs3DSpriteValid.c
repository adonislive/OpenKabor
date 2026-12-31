/* 0x1000a6d0 t3dIs3DSpriteValid: 1 for a 3D sprite (type 0x0c) with a definition (type 0x0b), else 0, also for a null pointer. */
#include "3dsprite.h"

int __cdecl t3dIs3DSpriteValid(Sprite3D* sprite)   /* 0x1000a6d0 */
{
    int result = 1;

    if (!sprite || !sprite->definition || sprite->definition->type != 0xb || sprite->type != 0xc)
        result = 0;
    return result;
}

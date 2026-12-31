/* 0x10011d20 t3dGetCompositeSpriteCenterOffset: copies the center offset of a composite sprite to `offset`. Gives 0. */
#include "Csprite.h"

int __cdecl t3dGetCompositeSpriteCenterOffset(CompositeSprite* sprite, T3D_XYZ* offset)   /* 0x10011d20 */
{
    *offset = sprite->centerOffset;
    return 0;
}

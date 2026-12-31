/* 0x10011d40 t3dSetCompositeSpriteCenterOffset: sets the center offset of a composite sprite: how far its middle is from the place of
   its actor. Gives 0. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteCenterOffset(CompositeSprite* sprite, const T3D_XYZ* offset)   /* 0x10011d40 */
{
    sprite->centerOffset = *offset;
    return 0;
}

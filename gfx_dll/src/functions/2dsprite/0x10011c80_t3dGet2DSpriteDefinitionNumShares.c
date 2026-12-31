/* 0x10011c80 t3dGet2DSpriteDefinitionNumShares: how many use a 2D sprite definition; its default instance counts as one.
   t3dGetCompositeSpriteDefinitionNumShares has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dGet2DSpriteDefinitionNumShares(Sprite2DDefinition* definition)   /* 0x10011c80 */
{
    return definition->shareCount;
}

/* 0x10011c80 t3dGet3DSpriteDefinitionNumShares: how many use a 3D sprite definition; its default instance counts as one.
   t3dGetCompositeSpriteDefinitionNumShares has the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionNumShares(Sprite3DDefinition* definition)   /* 0x10011c80 */
{
    return definition->shareCount;
}

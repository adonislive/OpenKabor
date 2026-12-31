/* 0x10011e20 t3dIs2DSpriteDefinitionInDictionary: 1 when a 2D sprite definition is in the world's dictionary, where its tag leads to it;
   else 0. t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dIs2DSpriteDefinitionInDictionary(Sprite2DDefinition* definition)   /* 0x10011e20 */
{
    return definition->flags & 1;
}

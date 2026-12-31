/* 0x10011e20 t3dIs3DSpriteDefinitionInDictionary: 1 when a 3D sprite definition is in the world's dictionary, where its tag leads to it; else 0.
   t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dIs3DSpriteDefinitionInDictionary(Sprite3DDefinition* definition)   /* 0x10011e20 */
{
    return definition->flags & 1;
}

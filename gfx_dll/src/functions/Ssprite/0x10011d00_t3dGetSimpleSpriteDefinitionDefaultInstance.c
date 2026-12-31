/* 0x10011d00 t3dGetSimpleSpriteDefinitionDefaultInstance: the default instance of a simple sprite definition: the sprite that new ones
   are copied from. t3dGetCompositeSpriteUpdateInterval has the same code; the linker kept one copy. */
#include "Ssprite.h"

SimpleSprite* __cdecl t3dGetSimpleSpriteDefinitionDefaultInstance(SimpleSpriteDefinition* definition)   /* 0x10011d00 */
{
    return definition->defaultInstance;
}

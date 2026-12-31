/* 0x1000c0c0 t3dShareSimpleSpriteDefinition: a simple sprite definition has one user more; while it has more than its default instance,
   t3dUndefineSimpleSprite 0x10022900 leaves it. Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dShareSimpleSpriteDefinition(SimpleSpriteDefinition* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}

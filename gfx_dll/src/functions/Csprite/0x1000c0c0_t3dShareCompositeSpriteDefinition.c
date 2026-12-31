/* 0x1000c0c0 t3dShareCompositeSpriteDefinition: a composite sprite definition has one user more; while it has more than its default
   instance, t3dUndefineCompositeSprite 0x10011610 leaves it. Gives 0. t3dShareActorDefinition has the same code; the linker kept one
   copy. */
#include "Csprite.h"

int __cdecl t3dShareCompositeSpriteDefinition(CompositeSpriteDefinition* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}

/* 0x1000c0c0 t3dShareCompositeSprite: a composite sprite has one user more; while it has any, t3dDestroyCompositeSprite 0x10011990
   leaves it. Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "Csprite.h"

int __cdecl t3dShareCompositeSprite(CompositeSprite* sprite)   /* 0x1000c0c0 */
{
    sprite->shareCount++;
    return 0;
}

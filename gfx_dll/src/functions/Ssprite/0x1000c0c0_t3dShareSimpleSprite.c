/* 0x1000c0c0 t3dShareSimpleSprite: a simple sprite has one user more; while it has any, t3dDestroySimpleSprite 0x10022be0 leaves it.
   Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dShareSimpleSprite(SimpleSprite* sprite)   /* 0x1000c0c0 */
{
    sprite->shareCount++;
    return 0;
}

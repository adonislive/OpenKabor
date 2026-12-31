/* 0x1000c0c0 t3dShare2DSprite: a 2D sprite has one user more; while it has any, t3dDestroy2DSprite 0x100098b0 leaves it. Gives 0.
   t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dShare2DSprite(Sprite2D* sprite)   /* 0x1000c0c0 */
{
    sprite->shareCount++;
    return 0;
}

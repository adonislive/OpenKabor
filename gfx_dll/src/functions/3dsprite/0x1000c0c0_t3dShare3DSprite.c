/* 0x1000c0c0 t3dShare3DSprite: a 3D sprite has one user more; while it has any, t3dDestroy3DSprite 0x1000a5e0 leaves it. Gives 0.
   t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dShare3DSprite(Sprite3D* sprite)   /* 0x1000c0c0 */
{
    sprite->shareCount++;
    return 0;
}

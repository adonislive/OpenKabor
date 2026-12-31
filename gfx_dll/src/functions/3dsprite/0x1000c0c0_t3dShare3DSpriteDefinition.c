/* 0x1000c0c0 t3dShare3DSpriteDefinition: a 3D sprite definition has one user more; while it has more than its default instance,
   t3dUndefine3DSprite 0x10009f30 leaves it. Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dShare3DSpriteDefinition(Sprite3DDefinition* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}

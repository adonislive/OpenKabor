/* 0x1000c0c0 t3dShare2DSpriteDefinition: a 2D sprite definition has one user more; while it has more than its default instance,
   t3dUndefine2DSprite 0x100094e0 leaves it. Gives 0. t3dShareActorDefinition has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dShare2DSpriteDefinition(Sprite2DDefinition* definition)   /* 0x1000c0c0 */
{
    definition->shareCount++;
    return 0;
}

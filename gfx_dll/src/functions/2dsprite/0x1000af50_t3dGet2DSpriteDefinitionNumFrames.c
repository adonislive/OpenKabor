/* 0x1000af50 t3dGet2DSpriteDefinitionNumFrames: how many frames a 2D sprite definition has. t3dGet3DSpriteCollisionVolume has the same
   code; the linker kept one copy. */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteDefinitionNumFrames(Sprite2DDefinition* definition)   /* 0x1000af50 */
{
    return definition->numFrames;
}

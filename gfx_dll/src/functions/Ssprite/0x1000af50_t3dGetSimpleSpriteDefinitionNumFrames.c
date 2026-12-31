/* 0x1000af50 t3dGetSimpleSpriteDefinitionNumFrames: how many frames a simple sprite definition has. t3dGet3DSpriteCollisionVolume has
   the same code; the linker kept one copy. */
#include "Ssprite.h"

unsigned int __cdecl t3dGetSimpleSpriteDefinitionNumFrames(SimpleSpriteDefinition* definition)   /* 0x1000af50 */
{
    return definition->numFrames;
}

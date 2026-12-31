/* 0x1000af50 t3dGetCompositeSpriteDefinitionNumFrames: how many frames a composite sprite definition has. t3dGet3DSpriteCollisionVolume
   has the same code; the linker kept one copy. */
#include "Csprite.h"

unsigned int __cdecl t3dGetCompositeSpriteDefinitionNumFrames(CompositeSpriteDefinition* definition)   /* 0x1000af50 */
{
    return definition->numFrames;
}

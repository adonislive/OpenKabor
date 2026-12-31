/* 0x1000af50 t3dGet3DSpriteDefinitionNumVertices: how many vertices a 3D sprite definition has. t3dGet3DSpriteCollisionVolume has the same code;
   the linker kept one copy. */
#include "3dsprite.h"

unsigned int __cdecl t3dGet3DSpriteDefinitionNumVertices(Sprite3DDefinition* definition)   /* 0x1000af50 */
{
    return definition->numVertices;
}

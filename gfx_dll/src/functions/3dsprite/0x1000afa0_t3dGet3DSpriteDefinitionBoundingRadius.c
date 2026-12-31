/* 0x1000afa0 t3dGet3DSpriteDefinitionBoundingRadius: the bounding radius of a 3D sprite definition; an actor's scale is not in it. The DLL
   exports the same code under four other names, which read the float at 0x28 of their own types. */
#include "3dsprite.h"

float __cdecl t3dGet3DSpriteDefinitionBoundingRadius(Sprite3DDefinition* definition)   /* 0x1000afa0 */
{
    return definition->boundingRadius;
}

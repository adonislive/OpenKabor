/* 0x10009ad0 t3dGet2DSpriteDefinitionBoundingRadius: the bounding radius of a 2D sprite definition; an actor's scale is not in it.
   The DLL exports the same code as t3dGetTrackDefaultSpeed. */
#include "2dsprite.h"

float __cdecl t3dGet2DSpriteDefinitionBoundingRadius(Sprite2DDefinition* definition)   /* 0x10009ad0 */
{
    return definition->boundingRadius;
}

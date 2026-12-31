/* 0x10011e50 t3dGetCompositeSpriteDefinitionBoundingRadius: the bounding radius of a composite sprite definition; an actor's scale is not
   in it. The DLL exports the same code as t3dGet2DSpriteConstantIntensity and other names of other kinds. */
#include "Csprite.h"

float __cdecl t3dGetCompositeSpriteDefinitionBoundingRadius(CompositeSpriteDefinition* definition)   /* 0x10011e50 */
{
    return definition->boundingRadius;
}

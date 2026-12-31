/* 0x10011c80 t3dGetCompositeSpriteDefinitionNumShares: how many use a composite sprite definition; its default instance counts as one.
   The DLL exports the same code as t3dGetCompositeSpriteNumShares, as the share count of 2D, 3D and simple sprites and of lights, each
   with its definition, and of actor definitions, and as t3dGetPointLightLightInstance. */
#include "Csprite.h"

int __cdecl t3dGetCompositeSpriteDefinitionNumShares(CompositeSpriteDefinition* definition)   /* 0x10011c80 */
{
    return definition->shareCount;
}

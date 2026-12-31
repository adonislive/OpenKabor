/* 0x10011cc0 t3dGetSphereListDefinitionNumSpheres: how many spheres a definition has. t3dGetCompositeSpriteCurrentFrame has the same
   code; the linker kept one copy. */
#include "Sphrlist.h"

unsigned int __cdecl t3dGetSphereListDefinitionNumSpheres(SphereListDefinition* definition)   /* 0x10011cc0 */
{
    return definition->numSpheres;
}

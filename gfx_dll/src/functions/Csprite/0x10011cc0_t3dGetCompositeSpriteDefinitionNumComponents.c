/* 0x10011cc0 t3dGetCompositeSpriteDefinitionNumComponents: how many components a composite sprite definition has.
   t3dGetCompositeSpriteCurrentFrame has the same code; the linker kept one copy. */
#include "Csprite.h"

unsigned int __cdecl t3dGetCompositeSpriteDefinitionNumComponents(CompositeSpriteDefinition* definition)   /* 0x10011cc0 */
{
    return definition->numComponents;
}

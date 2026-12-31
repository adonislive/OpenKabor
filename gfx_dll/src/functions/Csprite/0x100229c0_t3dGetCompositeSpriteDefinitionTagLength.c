/* 0x100229c0 t3dGetCompositeSpriteDefinitionTagLength: how long the tag of a composite sprite definition is without the 0 at the end, 0
   for none. t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "Csprite.h"

#include <string.h>

unsigned int __cdecl t3dGetCompositeSpriteDefinitionTagLength(CompositeSpriteDefinition* definition)   /* 0x100229c0 */
{
    if (!definition->tag)
        return 0;
    return strlen(definition->tag);
}

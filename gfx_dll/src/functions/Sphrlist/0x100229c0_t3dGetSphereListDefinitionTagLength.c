/* 0x100229c0 t3dGetSphereListDefinitionTagLength: how many letters a sphere list definition's tag has, 0 without a tag.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "Sphrlist.h"

#include <string.h>

unsigned int __cdecl t3dGetSphereListDefinitionTagLength(SphereListDefinition* definition)   /* 0x100229c0 */
{
    if (!definition->tag)
        return 0;
    return strlen(definition->tag);
}

/* 0x100229c0 t3dGetPolyhedronDefinitionTagLength: how many letters a polyhedron definition's tag has, 0 without a tag.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "Polyhdrn.h"

#include <string.h>

unsigned int __cdecl t3dGetPolyhedronDefinitionTagLength(PolyhedronDefinition* definition)   /* 0x100229c0 */
{
    if (!definition->tag)
        return 0;
    return strlen(definition->tag);
}

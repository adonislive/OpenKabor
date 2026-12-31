/* 0x1000a0a0 t3dGetPolyhedronDefinitionTag: copies a polyhedron definition's tag to tag, or an empty string when it has none. How much
   room tag has is not asked: it takes t3dGetPolyhedronDefinitionTagLength 0x100229c0 + 1 bytes. Gives 0. t3dGet3DSpriteDefinitionTag has
   the same code; the linker kept one copy. */
#include "Polyhdrn.h"

#include <string.h>

int __cdecl t3dGetPolyhedronDefinitionTag(PolyhedronDefinition* definition, char* tag)   /* 0x1000a0a0 */
{
    if (!definition->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, definition->tag);
    return 0;
}

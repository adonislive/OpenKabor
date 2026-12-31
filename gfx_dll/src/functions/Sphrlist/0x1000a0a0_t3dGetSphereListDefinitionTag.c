/* 0x1000a0a0 t3dGetSphereListDefinitionTag: copies a sphere list definition's tag to tag, or an empty string when it has none. How much
   room tag has is not asked: it takes t3dGetSphereListDefinitionTagLength 0x100229c0 + 1 bytes. Gives 0. t3dGet3DSpriteDefinitionTag has
   the same code; the linker kept one copy. */
#include "Sphrlist.h"

#include <string.h>

int __cdecl t3dGetSphereListDefinitionTag(SphereListDefinition* definition, char* tag)   /* 0x1000a0a0 */
{
    if (!definition->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, definition->tag);
    return 0;
}

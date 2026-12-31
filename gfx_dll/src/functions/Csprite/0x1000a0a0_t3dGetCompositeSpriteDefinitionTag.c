/* 0x1000a0a0 t3dGetCompositeSpriteDefinitionTag: copies the tag of a composite sprite definition to `tag`, which must have room for it;
   an empty string when there is none. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Csprite.h"

#include <string.h>

int __cdecl t3dGetCompositeSpriteDefinitionTag(CompositeSpriteDefinition* definition, char* tag)   /* 0x1000a0a0 */
{
    if (!definition->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, definition->tag);
    return 0;
}

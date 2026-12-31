/* 0x1000a0a0 t3dGetActorDefinitionTag: copies the definition's tag to `tag`, which must have room for it, or an empty string when it has
   none. Gives 0. t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Actor.h"

#include <string.h>

int __cdecl t3dGetActorDefinitionTag(T3D_ACTORDEFINITION* definition, char* tag)   /* 0x1000a0a0 */
{
    if (!definition->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, definition->tag);
    return 0;
}

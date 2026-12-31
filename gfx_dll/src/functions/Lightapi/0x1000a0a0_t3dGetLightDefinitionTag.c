/* 0x1000a0a0 t3dGetLightDefinitionTag: copies a definition's tag (its name) to tag, an empty string if it has none. Gives 0.
   t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Lightapi.h"

#include <string.h>

int __cdecl t3dGetLightDefinitionTag(T3D_LIGHTDEFINITION* definition, char* tag)   /* 0x1000a0a0 */
{
    if (!definition->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, definition->tag);
    return 0;
}

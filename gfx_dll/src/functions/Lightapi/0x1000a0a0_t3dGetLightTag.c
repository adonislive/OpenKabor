/* 0x1000a0a0 t3dGetLightTag: copies a light's tag (its name) to tag, an empty string if it has none. Gives 0.
   t3dGet3DSpriteDefinitionTag has the same code; the linker kept one copy. */
#include "Lightapi.h"

#include <string.h>

int __cdecl t3dGetLightTag(T3D_LIGHTINSTANCE* light, char* tag)   /* 0x1000a0a0 */
{
    if (!light->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, light->tag);
    return 0;
}

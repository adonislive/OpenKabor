/* 0x100229c0 t3dGetLightTagLength: how long a light's tag is without the 0 at the end, 0 for none.
   t3dGetSimpleSpriteDefinitionTagLength has the same code; the linker kept one copy. */
#include "Lightapi.h"

#include <string.h>

unsigned int __cdecl t3dGetLightTagLength(T3D_LIGHTINSTANCE* light)   /* 0x100229c0 */
{
    if (!light->tag)
        return 0;
    return strlen(light->tag);
}

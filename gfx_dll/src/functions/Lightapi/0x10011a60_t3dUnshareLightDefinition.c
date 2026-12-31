/* 0x10011a60 t3dUnshareLightDefinition: counts one user of a definition less. Gives 0. t3dUnshareCompositeSprite has the same code; the
   linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dUnshareLightDefinition(T3D_LIGHTDEFINITION* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}

/* 0x10011c80 t3dGetLightDefinitionNumShares: how many use a definition. t3dGetCompositeSpriteDefinitionNumShares has the same code; the
   linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dGetLightDefinitionNumShares(T3D_LIGHTDEFINITION* definition)   /* 0x10011c80 */
{
    return definition->shareCount;
}

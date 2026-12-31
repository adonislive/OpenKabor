/* 0x10011c80 t3dGetLightNumShares: how many use a light. t3dGetCompositeSpriteDefinitionNumShares has the same code; the linker kept
   one copy. */
#include "Lightapi.h"

int __cdecl t3dGetLightNumShares(T3D_LIGHTINSTANCE* light)   /* 0x10011c80 */
{
    return light->shareCount;
}

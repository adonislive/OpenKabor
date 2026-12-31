/* 0x10011e20 t3dIsPointLightInDictionary: whether a point light is in the world's dictionary, by its tag.
   t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dIsPointLightInDictionary(T3D_POINTLIGHT* light)   /* 0x10011e20 */
{
    return light->flags & 1;
}

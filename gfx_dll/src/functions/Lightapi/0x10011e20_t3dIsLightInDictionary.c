/* 0x10011e20 t3dIsLightInDictionary: whether a light is in the world's dictionary, by its tag. t3dIsCompositeSpriteInDictionary has the
   same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dIsLightInDictionary(T3D_LIGHTINSTANCE* light)   /* 0x10011e20 */
{
    return light->flags & 1;
}

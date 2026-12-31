/* 0x10011a60 t3dUnshareLight: counts one user of a light less. Gives 0. t3dUnshareCompositeSprite has the same code; the linker kept
   one copy. */
#include "Lightapi.h"

int __cdecl t3dUnshareLight(T3D_LIGHTINSTANCE* light)   /* 0x10011a60 */
{
    light->shareCount--;
    return 0;
}

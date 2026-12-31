/* 0x1000c0c0 t3dShareLight: counts one user of a light more. Gives 0. t3dShareActorDefinition has the same code; the linker kept one
   copy. */
#include "Lightapi.h"

int __cdecl t3dShareLight(T3D_LIGHTINSTANCE* light)   /* 0x1000c0c0 */
{
    light->shareCount++;
    return 0;
}

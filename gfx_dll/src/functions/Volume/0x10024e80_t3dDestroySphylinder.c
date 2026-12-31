/* 0x10024e80 t3dDestroySphylinder: frees a sphylinder. Gives 0. t3dDestroyPlane has the same code; the linker kept one copy. */
#include "Volume.h"

int __cdecl t3dDestroySphylinder(void* sphylinder)   /* 0x10024e80 */
{
    if (sphylinder)
        t3dFreeMemory(sphylinder);
    return 0;
}

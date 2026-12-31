/* 0x10024e80 t3dDestroyXYZSphere: frees a sphere. Gives 0. t3dDestroyPlane has the same code; the linker kept one copy. */
#include "Volume.h"

int __cdecl t3dDestroyXYZSphere(void* sphere)   /* 0x10024e80 */
{
    if (sphere)
        t3dFreeMemory(sphere);
    return 0;
}

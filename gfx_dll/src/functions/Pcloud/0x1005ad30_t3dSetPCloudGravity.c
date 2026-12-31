// COMPILE_FLAGS: /O2
/* 0x1005ad30 t3dSetPCloudGravity: sets how strong the gravity of a cloud is, and flag 0x1000 to match: on, or off for 0. Its direction or
   point stays as it is. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudGravity(T3D_PARTICLECLOUDINSTANCE* cloud, float strength)
{
    cloud->base.gravityStrength = strength;
    if (strength != 0.0f) {
        cloud->base.flags |= 0x1000;
        return 0;
    }
    cloud->base.flags &= ~0x1000;
    return 0;
}

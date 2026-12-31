// COMPILE_FLAGS: /O2
/* 0x1005ace0 t3dSetPCloudFlags: sets all the flags of a cloud at once; Pcloudbase.h lists what each bit does. Gives 0.
   t3dSetWorldUserData has the same code; the linker kept one copy. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudFlags(T3D_PARTICLECLOUDINSTANCE* cloud, int flags)
{
    cloud->base.flags = flags;
    return 0;
}

// COMPILE_FLAGS: /O2
/* 0x1005cc90 t3dFreePCloudInstBase: frees a cloud's particles, which t3dInitPCloudInstBase allocated; the cloud itself stays. Gives 0. */
#include "Pcloudbase.h"
#include "T3dmem.h"

int __cdecl t3dFreePCloudInstBase(T3D_PARTICLECLOUDINSTANCE_BASE* cloud)
{
    if (cloud->particles)
        t3dFreeMemory(cloud->particles);
    return 0;
}

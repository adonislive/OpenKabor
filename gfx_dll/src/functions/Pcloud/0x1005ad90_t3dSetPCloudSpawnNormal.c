// COMPILE_FLAGS: /O2
/* 0x1005ad90 t3dSetPCloudSpawnNormal: sets the direction that a cloud's new particles go in (spawn types 0, 4 and 5), the middle of the cone
   they go in (type 3) or the direction their circle or disc faces (types 2, 4 and 5). Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudSpawnNormal(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_XYZ* normal)
{
    t3dSetPCloudBaseSpawnNormal(&cloud->base, normal);
    return 0;
}

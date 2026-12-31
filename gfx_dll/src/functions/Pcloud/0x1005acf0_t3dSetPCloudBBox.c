// COMPILE_FLAGS: /O2
/* 0x1005acf0 t3dSetPCloudBBox: sets the bounds of a cloud, two corners in the world. With flag 0x200 the cloud is drawn only while they are in
   view; with flag 0x400 t3dUpdateParticle 0x1005ce60 changes them so that the particles are inside. Gives 0. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudBBox(T3D_PARTICLECLOUDINSTANCE* cloud, T3D_XYZ* min, T3D_XYZ* max)
{
    cloud->base.min = *min;
    cloud->base.max = *max;
    return 0;
}

// COMPILE_FLAGS: /O2
/* 0x1005ccb0 t3dSetPCloudBaseSpawnNormal: sets the direction new particles start in. For the spawn types with a circle, a cone or a disc
   (2 to 5) it also works out two axes across it: with the z axis, or with the x axis when the direction runs along z. Gives 0.
   The DLL's own mistake: neither the direction nor the two axes are brought to length 1. They are right only for a direction of length 1
   that is straight up, straight down or level. With any other the circle, cone or disc gets the wrong size and can be oval. With 0, 0, 0
   all three are 0: every new particle starts in the middle, without speed. */
#include "Pcloudbase.h"

int __cdecl t3dSetPCloudBaseSpawnNormal(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_XYZ* normal)
{
    T3D_XYZ n;
    T3D_XYZ side;
    T3D_XYZ up;
    T3D_XYZ axis;
    int type;

    cloud->spawnNormal = *normal;
    type = cloud->definition->spawnType;
    if (type == 4 || type == 2 || type == 5 || type == 3) {
        n = *normal;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        side.x = n.y * axis.z - n.z * axis.y;
        side.y = n.z * axis.x - n.x * axis.z;
        side.z = n.x * axis.y - n.y * axis.x;
        if (side.x < 0.0001f && side.x > -0.0001f && side.y < 0.0001f && side.y > -0.0001f
            && side.z < 0.0001f && side.z > -0.0001f) {
            axis.x = 1.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            side.x = n.y * axis.z - n.z * axis.y;
            side.y = n.z * axis.x - n.x * axis.z;
            side.z = n.x * axis.y - n.y * axis.x;
        }
        up.x = side.y * n.z - side.z * n.y;
        up.y = side.z * n.x - side.x * n.z;
        up.z = side.x * n.y - side.y * n.x;
        cloud->spawnFrame[0].x = up.x;
        cloud->spawnFrame[0].y = up.y;
        cloud->spawnFrame[0].z = up.z;
        cloud->spawnFrame[1].x = side.x;
        cloud->spawnFrame[1].y = side.y;
        cloud->spawnFrame[1].z = side.z;
        cloud->spawnFrame[2].x = n.x;
        cloud->spawnFrame[2].y = n.y;
        cloud->spawnFrame[2].z = n.z;
    }
    return 0;
}

/* 0x1001f450 t3dGetRegionBoundingSphere: copies the sphere that is around a region to sphere. Gives 0. */
#include "Region.h"

int __cdecl t3dGetRegionBoundingSphere(T3D_REGION* region, T3D_XYZSPHERE* sphere)   /* 0x1001f450 */
{
    *sphere = region->boundingSphere;
    return 0;
}

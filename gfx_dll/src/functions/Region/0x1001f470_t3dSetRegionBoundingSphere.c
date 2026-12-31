/* 0x1001f470 t3dSetRegionBoundingSphere: puts another sphere around a region. Gives 0. */
#include "Region.h"

int __cdecl t3dSetRegionBoundingSphere(T3D_REGION* region, T3D_XYZSPHERE* sphere)   /* 0x1001f470 */
{
    region->boundingSphere = *sphere;
    return 0;
}

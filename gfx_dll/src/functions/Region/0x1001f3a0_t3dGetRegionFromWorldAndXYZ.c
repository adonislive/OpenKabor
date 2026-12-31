/* 0x1001f3a0 t3dGetRegionFromWorldAndXYZ: the region a place is in, or 0 when it is in none; found as t3dGetRegionNumberFromWorldAndXYZ
   0x1001f320 does it. */
#include "Region.h"

static __inline unsigned int findRegion(T3D_WORLD* world, T3D_XYZ* location)
{
    float x = location->x;
    float y = location->y;
    float z = location->z;
    WorldNode* node = world->nodes;

    while (node) {
        if (node->regionNumber)
            break;
        if (x * node->normal[0] + y * node->normal[1] + z * node->normal[2] >= -node->distance)
            node = node->front;
        else
            node = node->back;
    }
    return node ? node->regionNumber - 1 : -1;
}

T3D_REGION* __cdecl t3dGetRegionFromWorldAndXYZ(T3D_WORLD* world, T3D_XYZ* location)   /* 0x1001f3a0 */
{
    unsigned int number = findRegion(world, location);

    return number < world->numRegions ? WORLD_REGION(world, number) : 0;
}

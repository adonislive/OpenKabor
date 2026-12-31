/* 0x1001f320 t3dGetRegionNumberFromWorldAndXYZ: the number of the region a place is in, or -1 when it is in none. It goes down the
   world's BSP tree, at each node to the side of the plane the place is on, until it comes to a region. */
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

unsigned int __cdecl t3dGetRegionNumberFromWorldAndXYZ(T3D_WORLD* world, T3D_XYZ* location)   /* 0x1001f320 */
{
    return findRegion(world, location);
}

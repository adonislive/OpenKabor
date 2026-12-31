/* 0x1001f430 t3dGetRegionFromRegionNumber: the region with this number. The number is not tested; it has to be below the world's number
   of regions. */
#include "Region.h"

T3D_REGION* __cdecl t3dGetRegionFromRegionNumber(T3D_WORLD* world, unsigned int number)   /* 0x1001f430 */
{
    return WORLD_REGION(world, number);
}

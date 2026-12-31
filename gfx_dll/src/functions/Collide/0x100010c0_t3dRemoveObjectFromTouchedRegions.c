/* 0x100010c0 t3dRemoveObjectFromTouchedRegions: takes an actor out of the contents of every region it touches, the one it is in last,
   and empties its list of the others. Gives 1, or -10048 when one of the regions had no actors. */
#include "Actor.h"
#include "Sphrupdt.h"

int __cdecl t3dRemoveObjectFromTouchedRegions(T3D_WORLD* world, T3D_ACTORINSTANCE* actor)   /* 0x100010c0 */
{
    int result = 1;
    T3D_REGION** regions = (T3D_REGION**)world->regionList;
    unsigned int* numbers = actor->otherRegionNumbers;
    unsigned int* place;
    int status;
    T3D_REGION* region;

    if (numbers) {
        place = numbers + actor->numOtherRegions;
        while (place-- > numbers) {
            region = regions[*place];
            status = _t3dDeleteObjectFromList(world, region, actor);
            if (status < 0)
                result = status;
        }
    }
    actor->numOtherRegions = 0;
    region = regions[actor->location.regionNumber];
    status = _t3dDeleteObjectFromList(world, region, actor);
    if (status < 0)
        return status;
    return result;
}

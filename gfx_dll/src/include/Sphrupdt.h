/* Sphrupdt.h -- the regions an actor touches: those its bounding sphere or its bounding box reaches, found down the world's BSP
   tree. Each such region has the actor in its contents, and the actor has each but the one it is in in its otherRegionNumbers. "Sphrupdt"
   is a hint from the Mac client's file list (SRC/collsn/Sphrupdt.c); nothing in this DLL names the file. */
#ifndef SPHRUPDT_H
#define SPHRUPDT_H

#include "World.h"
#include "Object.h"
#include "Zoneapi.h"

int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);              /* 0x10047820 */
int __cdecl _t3dDeleteObjectFromList(T3D_WORLD* world, T3D_REGION* region, T3D_ACTORINSTANCE* actor);                         /* 0x10008760 */
int __cdecl _t3dUpdateTouchedRegionsForSphere(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, float radius, unsigned int last);   /* 0x100087d0 */
int __cdecl s3dUpdateTouchedRegionsForBoundingBox(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_XYZ* offset, T3D_XYZ* box,
    unsigned int last);                                                                                                       /* 0x10008b60 */

/* takes the actor out of the region's contents; -10048 when the contents are empty (_t3dDeleteObjectFromList 0x10008760; the two
   functions after it have this code in them too) */
static __inline int removeActorFromRegion(T3D_REGION* region, T3D_ACTORINSTANCE* actor)
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    unsigned int count = contents->numActors;
    unsigned int* place;
    unsigned int* end;
    unsigned int index;
    unsigned int id;

    if (!count)
        return -10048;
    place = contents->actorNumbers;
    id = actor->number;
    for (end = place + count, index = 0; place < end; place++, index++) {
        if (*place == id) {
            contents->numActors = count - 1;
            if (index != contents->numActors)
                memmove(place, place + 1, (contents->numActors - index) * sizeof(unsigned int));
            break;
        }
    }
    return 1;
}

/* puts the actor into the region's contents when it is not there yet, and gives its place there. The 0 for no memory never comes:
   t3dAllocateMemory 0x10081140 ends the program instead. _t3dUpdateTouchedRegionsForSphere 0x100087d0 and
   s3dUpdateTouchedRegionsForBoundingBox 0x10008b60 have this code in them; the name is ours */
static __inline unsigned int* addActorToRegion(T3D_REGION* region, T3D_ACTORINSTANCE* actor)
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    unsigned int* place;
    unsigned int* end;
    unsigned int* list;
    unsigned int room;
    unsigned int id;

    place = contents->actorNumbers;
    end = place + contents->numActors;
    id = actor->number;
    for (; place < end; place++)
        if (*place == id)
            return place;
    if (contents->numActors >= contents->maxActors) {
        room = contents->maxActors;
        room += room / 4;
        list = (unsigned int*)t3dAllocateMemory(room * sizeof(unsigned int));
        if (!list)
            return 0;
        memcpy(list, contents->actorNumbers, contents->numActors * sizeof(unsigned int));
        t3dFreeMemory(contents->actorNumbers);
        contents->maxActors = room;
        contents->actorNumbers = list;
    }
    place = &contents->actorNumbers[contents->numActors];
    *place = actor->number;
    contents->numActors++;
    return place;
}

#endif

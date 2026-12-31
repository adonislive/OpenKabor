/* 0x10008b60 s3dUpdateTouchedRegionsForBoundingBox: finds the regions an actor touches with its bounding box. box has the least and the
   greatest corner; offset is added, then the box is scaled, turned and placed as the actor is. The rest is as in
   _t3dUpdateTouchedRegionsForSphere 0x100087d0, with the eight corners tested against each plane of the tree, and gives the same. The
   DLL's own mistake: flag 0x80000000 is not looked at. An actor that has it has no room for region numbers, and a quarter more of nothing
   is nothing; at the second other region this gives -1 and the actor keeps a pointer to freed memory. Only an actor from a world file can
   have that flag and a bounding box, eqgame's own don't use the box. Named as in the Mac and PPC clients, updateActorRegionCollisions
   here before; t3dUpdateTouchedRegions 0x10001000 calls it. */
#include "Sphrupdt.h"

/* removeActorFromRegion with the start of the contents in a local of its own: only so do the registers come out as in the DLL */
static __inline int removeActorFromOtherRegion(T3D_REGION* region, T3D_ACTORINSTANCE* actor)
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;
    unsigned int count = contents->numActors;
    unsigned int* list;
    unsigned int* place;
    unsigned int* end;
    unsigned int index;
    unsigned int id;

    if (!count)
        return -10048;
    list = contents->actorNumbers;
    id = actor->number;
    for (place = list, end = list + count, index = 0; place < end; place++, index++) {
        if (*place == id) {
            contents->numActors = count - 1;
            if (index != contents->numActors)
                memmove(place, place + 1, (contents->numActors - index) * sizeof(unsigned int));
            break;
        }
    }
    return 1;
}

int __cdecl s3dUpdateTouchedRegionsForBoundingBox(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_XYZ* offset, T3D_XYZ* box,
    unsigned int last)   /* 0x10008b60 */
{
    unsigned int depthRoom = world->maxNodeStack;
    unsigned int* count = &actor->numOtherRegions;
    unsigned int* numbers = actor->otherRegionNumbers;
    unsigned int room = actor->maxOtherRegions;
    unsigned int current = actor->location.regionNumber;
    unsigned int* place;
    unsigned int* end;
    float (*axes)[3];
    T3D_XYZ corners[8];
    float x;
    float y;
    float z;
    float distance;
    int i;
    int front;
    int back;
    unsigned int depth;
    unsigned int number;
    WorldNode* node;
    WorldNode** top;
    WorldNode** stack;

    _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
    corners[0].x = box[0].x; corners[0].y = box[0].y; corners[0].z = box[0].z;
    corners[1].x = box[1].x; corners[1].y = box[0].y; corners[1].z = box[0].z;
    corners[2].x = box[0].x; corners[2].y = box[1].y; corners[2].z = box[0].z;
    corners[3].x = box[1].x; corners[3].y = box[1].y; corners[3].z = box[0].z;
    corners[4].x = box[0].x; corners[4].y = box[0].y; corners[4].z = box[1].z;
    corners[5].x = box[1].x; corners[5].y = box[0].y; corners[5].z = box[1].z;
    corners[6].x = box[0].x; corners[6].y = box[1].y; corners[6].z = box[1].z;
    corners[7].x = box[1].x; corners[7].y = box[1].y; corners[7].z = box[1].z;
    axes = actor->objectToWorld;
    for (i = 0; i < 8; i++) {
        x = corners[i].x + offset->x;
        y = corners[i].y + offset->y;
        z = corners[i].z + offset->z;
        corners[i].x = x * axes[0][0] + y * axes[1][0] + z * axes[2][0] + actor->location.position.x;
        corners[i].y = x * axes[0][1] + y * axes[1][1] + z * axes[2][1] + actor->location.position.y;
        corners[i].z = x * axes[0][2] + y * axes[1][2] + z * axes[2][2] + actor->location.position.z;
    }
    if (last != current)
        removeActorFromRegion(WORLD_REGION(world, last), actor);
    for (place = numbers, end = numbers + *count; place < end; place++)
        removeActorFromOtherRegion(WORLD_REGION(world, *place), actor);
    *count = 0;
    depth = 0;
    node = world->nodes;
    top = world->nodeStack;
    while (node) {
        while (node && !node->regionNumber) {
            front = 0;
            back = 0;
            for (i = 0; i < 8; i++) {
                if (front && back)
                    break;
                distance = node->normal[0] * corners[i].x + node->normal[1] * corners[i].y
                    + node->normal[2] * corners[i].z + node->distance;
                if (distance >= 0.0f)
                    front = 1;
                else
                    back = 1;
            }
            if (front) {
                if (back && node->back) {
                    if (depth >= depthRoom) {
                        depthRoom += depthRoom / 4 + 1;
                        stack = (WorldNode**)t3dReallocateMemory(world->nodeStack, depthRoom * sizeof(WorldNode*));
                        if (!stack)
                            return -49858;
                        world->nodeStack = stack;
                        world->maxNodeStack = depthRoom;
                        top = stack + depth;
                    }
                    *top++ = node;
                    depth++;
                }
                node = node->front;
            } else
                node = node->back;
        }
        if (node) {
            number = node->regionNumber - 1;
            if (!addActorToRegion(WORLD_REGION(world, number), actor))
                return -1;
            if (number != current) {
                if (*count >= room) {
                    room += room / 4;
                    place = (unsigned int*)t3dReallocateMemory(actor->otherRegionNumbers, room * sizeof(unsigned int));
                    if (!place)
                        return -1;
                    actor->otherRegionNumbers = place;
                    actor->maxOtherRegions = room;
                    numbers = place;
                }
                numbers[*count] = number;
                (*count)++;
            }
            node = 0;
        }
        if (depth > 0) {
            node = (*--top)->back;
            depth--;
        }
    }
    return 1;
}

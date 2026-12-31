/* 0x100087d0 _t3dUpdateTouchedRegionsForSphere: finds the regions an actor touches with a sphere of this radius; last is the region it
   was in. The actor leaves the lists of all regions it touched, then goes down the world's BSP tree: each region reached gets the actor
   into its list, and the actor gets the numbers of all but the one it is in. With flag 0x80000000 it touches only the region it is in,
   and its own list is left alone. Gives 1, or -49858 when the stack of nodes and -1 when the actor's own list can't grow because memory
   is short. A region's list always gets its memory: t3dAllocateMemory 0x10081140 ends the program when there is none. Named as in the Mac
   and PPC clients, updateRegionCollisions here before; t3dUpdateTouchedRegions 0x10001000 calls it. */
#include "Sphrupdt.h"

int __cdecl _t3dUpdateTouchedRegionsForSphere(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, float radius, unsigned int last)   /* 0x100087d0 */
{
    unsigned int depthRoom = world->maxNodeStack;
    unsigned int* numbers = actor->otherRegionNumbers;
    unsigned int room = actor->maxOtherRegions;
    unsigned int current = actor->location.regionNumber;
    unsigned int* place;
    unsigned int* end;
    int only;
    float x;
    float y;
    float z;
    float distance;
    unsigned int depth;
    unsigned int number;
    WorldNode* node;
    WorldNode** top;
    WorldNode** stack;

    if (last != current)
        removeActorFromRegion(WORLD_REGION(world, last), actor);
    if (!(actor->flags & 0x80000000)) {
        only = 0;
        for (place = numbers, end = numbers + actor->numOtherRegions; place < end; place++)
            removeActorFromRegion(WORLD_REGION(world, *place), actor);
        actor->numOtherRegions = 0;
    } else
        only = 1;
    x = actor->location.position.x;
    y = actor->location.position.y;
    z = actor->location.position.z;
    depth = 0;
    node = world->nodes;
    top = world->nodeStack;
    while (node) {
        while (node && !node->regionNumber) {
            distance = node->normal[0] * x + node->normal[1] * y + node->normal[2] * z + node->distance;
            if (distance >= -radius) {
                if (distance <= radius && node->back) {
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
            if (!only || number == current) {
                if (!addActorToRegion(WORLD_REGION(world, number), actor))
                    return -1;
                if (number != current) {
                    if (actor->numOtherRegions >= room) {
                        room += room / 4;
                        place = (unsigned int*)t3dReallocateMemory(actor->otherRegionNumbers, room * sizeof(unsigned int));
                        if (!place)
                            return -1;
                        actor->otherRegionNumbers = place;
                        actor->maxOtherRegions = room;
                        numbers = place;
                    }
                    numbers[actor->numOtherRegions] = number;
                    actor->numOtherRegions++;
                }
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

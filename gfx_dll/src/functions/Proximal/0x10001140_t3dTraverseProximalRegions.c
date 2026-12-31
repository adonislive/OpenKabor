/* 0x10001140 _t3dTraverseProximalRegions: goes down the world's BSP tree and calls the callback for each region that a sphere reaches.
   Only the planes on the way are tested, so near a corner that can be a region the sphere doesn't quite touch. Gives 0, or what the
   callback gave when that was not 0 (it stops there), or -49858 when the stack of nodes can't grow because memory is short. The name is
   the Mac client's, whose function has the same body. */
#include "Proximal.h"

int __cdecl _t3dTraverseProximalRegions(T3D_WORLD* world, T3D_XYZ* position, float radius,
    ProximalRegionCallback callback, void* data)   /* 0x10001140 */
{
    int result = 0;
    float x, y, z;
    unsigned int depthRoom = world->maxNodeStack;
    WorldNode* node = world->nodes;
    WorldNode** top = world->nodeStack;
    WorldNode** stack;
    unsigned int depth;
    float distance;

    x = position->x;
    y = position->y;
    z = position->z;
    depth = 0;

    for (;;) {
        while (node && !node->regionNumber) {
            distance = node->normal[0] * x + node->normal[1] * y + node->normal[2] * z + node->distance;
            if (distance >= -radius) {
                if (distance <= radius && node->back) {
                    if (depth >= depthRoom) {
                        depthRoom += depthRoom / 4 + 1;
                        stack = (WorldNode**)t3dReallocateMemory(world->nodeStack, depthRoom * sizeof(WorldNode*));
                        if (!stack) {
                            result = -49858;
                            goto done;
                        }
                        world->nodeStack = stack;
                        world->maxNodeStack = depthRoom;
                        top = stack + depth;
                    }
                    *top++ = node->back;
                    depth++;
                }
                node = node->front;
            } else
                node = node->back;
        }
        if (node) {
            result = callback(world, WORLD_REGION(world, node->regionNumber - 1), data);
            if (result)
                return result;
        }
        if (!depth)
            break;
        node = *--top;
        depth--;
    }
done:
    return result;
}

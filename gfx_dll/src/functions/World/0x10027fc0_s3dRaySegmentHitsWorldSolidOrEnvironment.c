/* 0x10027fc0 s3dRaySegmentHitsWorldSolidOrEnvironment: does the line from start to end leave the world's regions (gives 1) or come into a
   region that has some of these flags (gives the flags it has of them)? Else 0, or -1 when the clip segment stack can't grow because
   memory is short (s3dReallocateClipSegmentStack 0x10008440). *hit: a little before the place, or the end. context isn't used. */
#include "Zoneapi.h"

int __cdecl s3dReallocateClipSegmentStack(T3D_WORLD* world);                   /* 0x10008440 */

int __cdecl s3dRaySegmentHitsWorldSolidOrEnvironment(T3D_WORLD* world, void* context, T3D_XYZ* start, T3D_XYZ* end,
    unsigned int flags, T3D_XYZ* hit)   /* 0x10027fc0 */
{
    T3D_XYZ from, to, lastFrom, lastTo, point;
    WorldNode* node;
    ClipSegment* stack;
    float startDistance, endDistance, t;
    T3D_REGION* region;
    int result = 0;

    if (s3dReallocateClipSegmentStack(world))
        return -1;
    from = *start;
    lastFrom = *start;
    to = *end;
    lastTo = *end;
    stack = world->clipSegmentStack;
    stack--;
    node = world->nodes;
    while (1) {
        if (!node) {
            lastTo.x -= lastFrom.x;
            lastTo.y -= lastFrom.y;
            lastTo.z -= lastFrom.z;
            hit->x = from.x - lastTo.x * 0.0001f;
            hit->y = from.y - lastTo.y * 0.0001f;
            hit->z = from.z - lastTo.z * 0.0001f;
            return 1;
        } else {
            if (!node->regionNumber) {
                startDistance = from.y * node->normal[1] + from.z * node->normal[2] + from.x * node->normal[0] + node->distance;
                endDistance = to.y * node->normal[1] + to.z * node->normal[2] + to.x * node->normal[0] + node->distance;
                if (startDistance >= 0.0f) {
                    if (endDistance < 0.0f) {
                        t = startDistance / (startDistance - endDistance);
                        stack++;
                        stack->node = node;
                        stack->side = 1;
                        stack->end = to;
                        to.x = (to.x - from.x) * t + from.x;
                        to.y = (to.y - from.y) * t + from.y;
                        to.z = (to.z - from.z) * t + from.z;
                    }
                    node = node->front;
                } else {
                    if (endDistance >= 0.0f) {
                        t = startDistance / (startDistance - endDistance);
                        stack++;
                        stack->node = node;
                        stack->side = 3;
                        stack->end = to;
                        to.x = (to.x - from.x) * t + from.x;
                        to.y = (to.y - from.y) * t + from.y;
                        to.z = (to.z - from.z) * t + from.z;
                    }
                    node = node->back;
                }
            }
            if (node && node->regionNumber) {
                region = WORLD_REGION(world, node->regionNumber - 1);
                if (region->flags & flags) {
                    lastTo.x -= lastFrom.x;
                    lastTo.y -= lastFrom.y;
                    lastTo.z -= lastFrom.z;
                    hit->x = from.x - lastTo.x * 0.0001f;
                    hit->y = from.y - lastTo.y * 0.0001f;
                    hit->z = from.z - lastTo.z * 0.0001f;
                    return region->flags & flags;
                }
                while (stack >= world->clipSegmentStack) {
                    node = stack->node;
                    if (stack->side == 1) {
                        node = node->back;
                        point = stack->end;
                        stack->end = from;
                        from = to;
                        to = point;
                        stack->side = 4;
                        break;
                    } else if (stack->side == 3) {
                        node = node->front;
                        point = stack->end;
                        stack->end = from;
                        from = to;
                        to = point;
                        stack->side = 2;
                        break;
                    } else {
                        from = stack->end;
                        stack--;
                    }
                }
                if (stack < world->clipSegmentStack) {
                    hit->x = lastTo.x;
                    hit->y = lastTo.y;
                    hit->z = lastTo.z;
                    return result;
                }
            }
        }
    }
}

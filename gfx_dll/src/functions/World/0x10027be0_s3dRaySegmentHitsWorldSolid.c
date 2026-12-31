/* 0x10027be0 s3dRaySegmentHitsWorldSolid: does the line from start to end leave the world's regions? Gives 1 or 0, or -1 when the clip
   segment stack can't grow because memory is short (s3dReallocateClipSegmentStack 0x10008440). *hit: a little before the place where it
   does, or the end.
   With 42, 42, 42 in *hit it asks something else: does the line hit the mesh of one of the regions it passes through? Actors are not
   tested, and faces with flag 0x01 or 0x10 are left out. It gives 1 when one is hit, else 0, and *hit stays 42; context is only for this.
   eqgame's CastRay 0x004f20db asks this way in zones for which ExpansionZone gives 3. The DLL's own mistake: when the stack can't grow here,
   s3dCollideRaySegmentWithWorldEx 0x10005460 leaves collision as it is, never set, and the answer is chance. */
#include "Zoneapi.h"
#include "s3dcoll.h"

int __cdecl s3dReallocateClipSegmentStack(T3D_WORLD* world);                   /* 0x10008440 */

int __cdecl s3dRaySegmentHitsWorldSolid(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end, T3D_XYZ* hit)   /* 0x10027be0 */
{
    T3D_XYZ from, to, lastFrom, lastTo, point;
    WorldNode* node;
    ClipSegment* stack;
    float startDistance, endDistance, t;

    if (hit->x == 42.0f && hit->y == 42.0f && hit->z == 42.0f) {
        S3D_RAYCOLLISION collision;

        s3dCollideRaySegmentWithWorldEx(world, context, start, end, 0, 0, 0, 0, 0, 0, &collision);
        if (collision.fraction < 1.0f)
            return 1;
        return 0;
    }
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
                    return 0;
                }
            }
        }
    }
}

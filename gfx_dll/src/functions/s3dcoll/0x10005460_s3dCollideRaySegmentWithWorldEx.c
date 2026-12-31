// COMPILE_FLAGS: /O2
/* 0x10005460 s3dCollideRaySegmentWithWorldEx: follows the ray from start to end down the world's BSP tree, front to back, cutting it at
   each plane it crosses (the far pieces wait on the clip segment stack). A region with one of the flags in stopFlags stops it there: the
   region's flags so asked for go in the record and come back. Otherwise the actors (only with testActors) and the mesh of each region it
   passes through are tested (s3dCollideRayWithRegion 0x10005a40), the nearest hit so far kept in the ray; 1 comes back if one was hit,
   else 0. The record gets the actor hit, or the region when it was its mesh, the sprite, the face (-1 without one) and how far along. The
   way out without memory for the stack is never taken: t3dAllocateMemory 0x10081140 ends the program instead. The DLL's own mistake: when a
   region stops the ray before an actor that was hit farther along, the record keeps that actor, sprite and face, with the region's flags
   and how far along the region is. It doesn't show in the game: only t3dComputeLinearParticleCollision_T3D 0x1005c6f0 asks for both, and it
   uses neither actor, sprite nor face. Every way out goes through the one return at the end. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Object.h"

int __cdecl s3dCollideRayWithRegion(S3D_COLLRAY_INFO* ray, T3D_REGION* region);           /* 0x10005a40 */

static __inline int s3dReallocateClipSegmentStack(T3D_WORLD* world)   /* 0x10008440, inlined here */
{
    int result = 0;
    unsigned int room = world->numRegions + 100;

    if (!world->clipSegmentStack || world->maxClipSegments < room) {
        if (!world->clipSegmentStack)
            world->clipSegmentStack = (ClipSegment*)t3dAllocateMemory(room * sizeof(ClipSegment));
        else
            world->clipSegmentStack = (ClipSegment*)t3dReallocateMemory(world->clipSegmentStack, room * sizeof(ClipSegment));
        if (!world->clipSegmentStack)
            result = -49858;
        else
            world->maxClipSegments = room;
    }
    return result;
}

int __cdecl s3dCollideRaySegmentWithWorldEx(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    int stopFlags, int testAllFaces, int testActors, ActorFilterFunc actorFilter, RenderMethodFilterFunc renderMethodFilter,
    unsigned long* data, S3D_RAYCOLLISION* collision)   /* 0x10005460 */
{
    float fromFraction, toFraction;
    T3D_XYZ from, to;
    float endDistance, startDistance;
    int result = 0;
    T3D_XYZ point;
    S3D_COLLRAY_INFO ray;
    float fraction, length;
    WorldNode* node;
    ClipSegment* stack;
    T3D_REGION* region;

    if (s3dReallocateClipSegmentStack(world))
        goto done;
    fromFraction = 0.0f;
    toFraction = 1.0f;
    unExcludeKey = ++unCollisionKey;
    ++unCollisionKey;
    ray.start = *start;
    from = *start;
    ray.end = *end;
    to = *end;
    ray.delta.x = ray.end.x - ray.start.x;
    ray.delta.y = ray.end.y - ray.start.y;
    ray.delta.z = ray.end.z - ray.start.z;
    length = ray.delta.x * ray.delta.x + ray.delta.y * ray.delta.y
        + ray.delta.z * ray.delta.z;
    ray.invLength = t3dFloatInvSqrt(length);
    ray.direction.x = ray.invLength * ray.delta.x;
    ray.direction.y = ray.invLength * ray.delta.y;
    ray.direction.z = ray.invLength * ray.delta.z;
    ray.world = world;
    ray.context = context;
    ray.testActors = testActors;
    ray.testAllFaces = testAllFaces;
    ray.actorFilter = actorFilter;
    ray.renderMethodFilter = renderMethodFilter;
    ray.actor = 0;
    ray.filterData = data;
    ray.hitActor = 0;
    ray.hitSprite = 0;
    ray.hitFace = 0;
    ray.hitFraction = 1.0f;
    node = world->nodes;
    stack = world->clipSegmentStack - 1;
    while (1) {
        if (fromFraction > ray.hitFraction)
            break;
        if (node) {
            if (!node->regionNumber) {
                startDistance = from.y * node->normal[1] + from.z * node->normal[2] + from.x * node->normal[0] + node->distance;
                endDistance = to.y * node->normal[1] + to.z * node->normal[2] + to.x * node->normal[0] + node->distance;
                if (startDistance >= 0.0f) {
                    if (endDistance < 0.0f) {
                        fraction = startDistance / (startDistance - endDistance);
                        stack++;
                        stack->node = node;
                        stack->side = 1;
                        stack->end = to;
                        stack->endFraction = toFraction;
                        toFraction = (toFraction - fromFraction) * fraction + fromFraction;
                        to.x = (to.x - from.x) * fraction + from.x;
                        to.y = (to.y - from.y) * fraction + from.y;
                        to.z = (to.z - from.z) * fraction + from.z;
                    }
                    node = node->front;
                } else {
                    if (endDistance >= 0.0f) {
                        fraction = startDistance / (startDistance - endDistance);
                        stack++;
                        stack->node = node;
                        stack->side = 3;
                        stack->end = to;
                        stack->endFraction = toFraction;
                        toFraction = (toFraction - fromFraction) * fraction + fromFraction;
                        to.x = (to.x - from.x) * fraction + from.x;
                        to.y = (to.y - from.y) * fraction + from.y;
                        to.z = (to.z - from.z) * fraction + from.z;
                    }
                    node = node->back;
                }
            }
            if (node) {
                if (!node->regionNumber)
                    continue;
                region = (T3D_REGION*)world->regionList[node->regionNumber - 1];
                if (region->flags & stopFlags) {
                    if (fromFraction < ray.hitFraction) {
                        ray.hitFraction = fromFraction;
                        result = region->flags & stopFlags;
                    }
                    collision->actor = ray.hitActor;
                    collision->sprite = ray.hitSprite;
                    collision->face = ray.hitFace - 1;
                    collision->fraction = ray.hitFraction;
                    collision->regionFlags = region->flags & stopFlags;
                    goto done;
                }
                if (s3dCollideRayWithRegion(&ray, region))
                    result = 1;
            }
        }
        /* back up the tree: on with the other side of the last plane where it is still to be done */
        while (stack >= world->clipSegmentStack) {
            node = stack->node;
            if (stack->side == 1) {
                node = node->back;
                fraction = stack->endFraction;
                point = stack->end;
                stack->end = from;
                stack->endFraction = fromFraction;
                from = to;
                fromFraction = toFraction;
                to = point;
                toFraction = fraction;
                stack->side = 4;
                break;
            } else if (stack->side == 3) {
                node = node->front;
                fraction = stack->endFraction;
                point = stack->end;
                stack->end = from;
                stack->endFraction = fromFraction;
                from = to;
                fromFraction = toFraction;
                to = point;
                toFraction = fraction;
                stack->side = 2;
                break;
            } else {
                from = stack->end;
                fromFraction = stack->endFraction;
                stack--;
            }
        }
        if (stack < world->clipSegmentStack)
            break;
    }
    collision->actor = ray.hitActor;
    collision->sprite = ray.hitSprite;
    collision->face = ray.hitFace - 1;
    collision->fraction = ray.hitFraction;
    collision->regionFlags = 0;
done:
    return result;
}

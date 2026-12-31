// COMPILE_FLAGS: /O2
/* 0x100019d0 s3dCollideSphereWithWorld (export): moves a sphere from start toward end until it hits something; each actor it hits is
   handed to the callback, and unless that says 1 the sphere goes through it and on; anything else it hits is handed over and stops it.
   *position: where it stopped, *direction and *distance: the way on from there, along what was hit, and how far. With an actor, its
   orientation is updated from the last hit. Without a callback the first actor stops it, but for anything else the callback is called
   without a test: the DLL's own mistake. With a radius of 0 s3dCollideMovingSphereWithWorld 0x10001e50 fills nothing in, and what stood in
   memory is taken for a hit: the DLL's own mistake too. Gives 0; the -1 for no memory never comes (t3dAllocateMemory 0x10081140 ends the
   program instead). */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Object.h"

int __cdecl s3dCollideMovingSphereWithWorld(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    float radius, ActorFilterFunc actorFilter, unsigned long* data, S3D_COLLISION* collision, int testActors);              /* 0x10001e50 */
int __cdecl s3dReorientActorFromCollision(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, S3D_COLLISION* collision);   /* 0x10001b60 */

int __cdecl s3dCollideSphereWithWorld(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    float radius, ActorFilterFunc actorFilter, CollisionCallbackFunc callback, unsigned long* data, T3D_XYZ* position, T3D_XYZ* direction,
    float* distance, T3D_ACTORINSTANCE* actor)   /* 0x100019d0 */
{
    T3D_XYZ delta;
    S3D_COLLISION collision;
    T3D_OBJECT* hit = 0;
    int result = 0;
    unsigned int room = world->numRegions + 100;

    if (!world->clipSegmentStack || world->maxClipSegments < room) {
        if (!world->clipSegmentStack)
            world->clipSegmentStack = (ClipSegment*)t3dAllocateMemory(room * sizeof(ClipSegment));
        else
            world->clipSegmentStack = (ClipSegment*)t3dReallocateMemory(world->clipSegmentStack, room * sizeof(ClipSegment));
        if (!world->clipSegmentStack)
            result = -1;
        else
            world->maxClipSegments = room;
    }
    if (result)
        return result;
    unExcludeKey = ++unCollisionKey;
    do {
        ++unCollisionKey;
        if (hit) {
            if (hit->type != 0x18) {
                callback(hit, data, collision.distance);
                break;
            }
            if (!callback || callback(hit, data, collision.distance) == 1)
                break;
            ((T3D_ACTORINSTANCE*)hit)->lastCollisionSearch = unExcludeKey;
        }
        s3dCollideMovingSphereWithWorld(world, context, start, end, radius, actorFilter, data, &collision, 1);
        hit = collision.object;
    } while (hit);
    if (actor)
        s3dReorientActorFromCollision(world, actor, &collision);
    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    position->x = collision.fraction * delta.x + start->x;
    position->y = collision.fraction * delta.y + start->y;
    position->z = collision.fraction * delta.z + start->z;
    *distance = collision.slideDistance;
    *direction = collision.slideDirection;
    return 0;
}

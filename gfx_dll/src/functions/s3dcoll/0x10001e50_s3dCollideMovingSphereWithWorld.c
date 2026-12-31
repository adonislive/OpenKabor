// COMPILE_FLAGS: /O2
/* 0x10001e50 s3dCollideMovingSphereWithWorld: follows a sphere moving from start to end down the world's BSP tree, as
   s3dCollideRaySegmentWithWorldEx 0x10005460 does a ray, but without cutting its way: a plane nearer than the radius sends it to both
   sides, the far one waiting on the clip segment stack (state 1: the front was taken first, 3: the back; 4 and 2: both were). Each
   region it touches is tested (s3dCollideMovingSphereWithRegion 0x10002480), and a hit draws the end in to where it is. The record
   gets what was hit, how far along, and the way on from there: its direction along the surface, turned a little off it. Gives 0, -1 for a
   radius of 0; the record is left as it is then. */
#include "s3dcoll.h"
#include "Zoneapi.h"
#include "Object.h"

int __cdecl stfdebug(const char* format, ...);                                              /* 0x10080f60 */
int __cdecl s3dCollideMovingSphereWithRegion(S3D_COLLSPHERE_INFO* sphere, T3D_REGION* region, int testActors);   /* 0x10002480 */

/* This one was not the first function in its file; the first is compiled a little differently (here: the order in the sums), so an empty
   function stands in front of it; the linker leaves it out. */
__inline void notFirst(void) { }
extern void notFirst(void);

int __cdecl s3dCollideMovingSphereWithWorld(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    float radius, ActorFilterFunc actorFilter, unsigned long* data, S3D_COLLISION* collision, int testActors)   /* 0x10001e50 */
{
    S3D_COLLSPHERE_INFO sphere;
    T3D_XYZ from, to;
    float length, startDistance, endDistance, d, scale;
    WorldNode* node;
    ClipSegment* stack;
    T3D_REGION* region;

    if (radius == 0.0f) {
        stfdebug("ERROR: fRadius is zero s3dCollideMovingSphereWithWorld!\n");
        return -1;
    }
    sphere.start = *start;
    sphere.end = *end;
    sphere.hitFraction = 1.0f;
    sphere.hitObject = 0;
    sphere.hitDag = 0;
    sphere.hitNormal.x = 0.0f;
    sphere.hitNormal.y = 0.0f;
    sphere.hitNormal.z = 0.0f;
    sphere.delta.x = sphere.end.x - sphere.start.x;
    sphere.delta.y = sphere.end.y - sphere.start.y;
    sphere.delta.z = sphere.end.z - sphere.start.z;
    length = sphere.delta.x * sphere.delta.x + sphere.delta.y * sphere.delta.y
        + sphere.delta.z * sphere.delta.z;
    if (length == 0.0f) {
        collision->fraction = 1.0f;
        collision->distance = 0.0f;
        collision->object = 0;
        collision->dag = 0;
        collision->slideDirection.x = 0.0f;
        collision->slideDirection.y = 0.0f;
        collision->slideDirection.z = 0.0f;
        collision->slideDistance = 0.0f;
        collision->normal = sphere.hitNormal;
        return 0;
    }
    length = t3dFloatSqrt(length);
    sphere.invLength = 1.0f / length;
    sphere.direction.x = sphere.invLength * sphere.delta.x;
    sphere.direction.y = sphere.invLength * sphere.delta.y;
    sphere.direction.z = sphere.invLength * sphere.delta.z;
    sphere.radius = radius;
    sphere.world = world;
    sphere.context = context;
    sphere.radiusSquared = radius * radius;
    sphere.invRadius = 1.0f / radius;
    sphere.actorFilter = actorFilter;
    sphere.filterData = data;
    from = sphere.start;
    to = sphere.end;
    node = world->nodes;
    stack = world->clipSegmentStack - 1;
    while (1) {
        if (node) {
            if (!node->regionNumber) {
                startDistance = from.x * node->normal[0] + from.y * node->normal[1] + from.z * node->normal[2] + node->distance;
                endDistance = to.x * node->normal[0] + to.y * node->normal[1] + to.z * node->normal[2] + node->distance;
                if (startDistance >= radius && endDistance >= radius) {
                    node = node->front;
                } else if (startDistance <= -radius && endDistance <= -radius) {
                    node = node->back;
                } else if (startDistance >= 0.0f) {
                    stack++;
                    stack->node = node;
                    stack->side = 1;
                    node = node->front;
                } else {
                    stack++;
                    stack->node = node;
                    stack->side = 3;
                    node = node->back;
                }
            }
            if (node) {
                if (!node->regionNumber)
                    continue;
                region = (T3D_REGION*)world->regionList[node->regionNumber - 1];
                if (region && s3dCollideMovingSphereWithRegion(&sphere, region, testActors)) {
                    to.x = sphere.hitFraction * sphere.delta.x + from.x;
                    to.y = sphere.hitFraction * sphere.delta.y + from.y;
                    to.z = sphere.hitFraction * sphere.delta.z + from.z;
                }
            }
        }
        /* back up the tree: on with the other side of the last plane where it is still to be done */
        while (stack >= world->clipSegmentStack) {
            node = stack->node;
            if (stack->side == 1) {
                if (from.x * node->normal[0] + from.y * node->normal[1] + from.z * node->normal[2] + node->distance < radius
                    || to.x * node->normal[0] + to.y * node->normal[1] + to.z * node->normal[2] + node->distance < radius) {
                    node = node->back;
                    stack->side = 4;
                    break;
                }
            } else if (stack->side == 3) {
                if (from.x * node->normal[0] + from.y * node->normal[1] + from.z * node->normal[2] + node->distance > -radius
                    || to.x * node->normal[0] + to.y * node->normal[1] + to.z * node->normal[2] + node->distance > -radius) {
                    node = node->front;
                    stack->side = 2;
                    break;
                }
            }
            stack--;
        }
        if (stack < world->clipSegmentStack)
            break;
    }
    if (sphere.hitFraction < 0.0f)
        sphere.hitFraction = 0.0f;
    collision->fraction = sphere.hitFraction;
    collision->distance = length * sphere.hitFraction;
    if (sphere.hitObject) {
        d = sphere.direction.x * sphere.hitNormal.x + sphere.direction.y * sphere.hitNormal.y
            + sphere.direction.z * sphere.hitNormal.z;
        collision->slideDirection.x = sphere.direction.x - d * sphere.hitNormal.x;
        collision->slideDirection.y = sphere.direction.y - d * sphere.hitNormal.y;
        collision->slideDirection.z = sphere.direction.z - d * sphere.hitNormal.z;
        d = collision->slideDirection.x * collision->slideDirection.x + collision->slideDirection.y * collision->slideDirection.y
            + collision->slideDirection.z * collision->slideDirection.z;
        if (d > 0.0f) {
            scale = t3dFloatInvSqrt(d);
            collision->slideDirection.x *= scale;
            collision->slideDirection.y *= scale;
            collision->slideDirection.z *= scale;
            d = collision->slideDirection.x * sphere.direction.x + collision->slideDirection.y * sphere.direction.y
                + collision->slideDirection.z * sphere.direction.z;
            if (d < 0.0f)
                d = -d;
            collision->slideDistance = (1.0f - sphere.hitFraction) * d * length;
            collision->slideDirection.x += sphere.hitNormal.x * 0.001f;
            collision->slideDirection.y += sphere.hitNormal.y * 0.001f;
            collision->slideDirection.z += sphere.hitNormal.z * 0.001f;
            d = collision->slideDirection.x * collision->slideDirection.x + collision->slideDirection.y * collision->slideDirection.y
                + collision->slideDirection.z * collision->slideDirection.z;
            scale = t3dFloatInvSqrt(d);
            collision->slideDirection.x *= scale;
            collision->slideDirection.y *= scale;
            collision->slideDirection.z *= scale;
        } else
            collision->slideDistance = 0.0f;
    } else {
        collision->slideDirection.x = 0.0f;
        collision->slideDirection.y = 0.0f;
        collision->slideDirection.z = 0.0f;
        collision->slideDistance = 0.0f;
    }
    collision->object = sphere.hitObject;
    collision->dag = sphere.hitDag;
    collision->normal = sphere.hitNormal;
    return 0;
}

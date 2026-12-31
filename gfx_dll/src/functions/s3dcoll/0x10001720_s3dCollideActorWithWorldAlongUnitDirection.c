// COMPILE_FLAGS: /O2
/* 0x10001720 s3dCollideActorWithWorldAlongUnitDirection (exported): moves the actor's collision sphere `length` along the unit
   direction `unit` with s3dCollideSphereWithWorld 0x100019d0 and puts the actor where it stopped (t3dSetActorLocation 0x1000d360).
   A sphere with a center of its own (0x2b) starts at the actor's place plus that center, scaled, and its stop is moved back by it.
   Gives 0 when the actor could be put there. Otherwise the actor goes back where it was, reported as the stop, with no direction and no
   distance, and the result is -49858, as for a volume of any other type. The actor must have a volume; that is not tested.
   The parentheses in the 0x2b arm make no code; each pair counts as a step for the compiler, which decides where it loads `world`
   for the first t3dSetActorLocation call. */
#include "Actor.h"
#include "s3dcoll.h"

int __cdecl s3dCollideSphereWithWorld(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    float radius, ActorFilterFunc actorFilter, CollisionCallbackFunc callback, unsigned long* data, T3D_XYZ* position, T3D_XYZ* direction,
    float* distance, struct T3D_tagACTORINSTANCE* actor);                                                      /* 0x100019d0 */
int __cdecl t3dSetActorLocation(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_LOCATION* location);   /* 0x1000d360 */

int __cdecl s3dCollideActorWithWorldAlongUnitDirection(T3D_ACTORINSTANCE* actor, T3D_WORLD* world, CollisionContext* context,
    T3D_XYZ* unit, float length, ActorFilterFunc actorFilter, CollisionCallbackFunc callback, unsigned long* data, T3D_XYZ* position,
    T3D_XYZ* direction, float* distance)   /* 0x10001720 */
{
    T3D_LOCATION location = actor->location;
    T3D_XYZ old, start, end;
    T3D_XYZSPHERE* sphere;
    int result;

    switch (actor->collisionVolume->type) {
    case 0x2a:   /* a sphere */
        old = location.position;
        end.x = length * unit->x + location.position.x;
        end.y = length * unit->y + location.position.y;
        end.z = length * unit->z + location.position.z;
        s3dCollideSphereWithWorld(world, context, &old, &end, ((Sphere*)actor->collisionVolume)->radius * actor->scaleFactor, actorFilter,
            callback, data, position, direction, distance, 0);
        location.position = *position;
        if (t3dSetActorLocation(world, actor, &location)) {
            location.position = old;
            t3dSetActorLocation(world, actor, &location);
            position->x = old.x;
            result = -49858;
            position->y = old.y;
            position->z = old.z;
            *distance = 0.0f;
            direction->x = 0.0f;
            direction->y = 0.0f;
            direction->z = 0.0f;
        } else
            result = 0;
        break;
    case 0x2b:   /* a sphere off its origin */
        sphere = (T3D_XYZSPHERE*)actor->collisionVolume;
        old = location.position;
        start.x = actor->scaleFactor * sphere->center.x + location.position.x;
        start.y = (actor->scaleFactor * sphere->center.y + location.position.y);
        start.z = sphere->center.z * actor->scaleFactor + location.position.z;
        end.x = (length * unit->x) + start.x;
        end.y = (length * unit->y + start.y);
        end.z = length * unit->z + start.z;
        s3dCollideSphereWithWorld(world, context, &start, &end, sphere->radius * actor->scaleFactor, actorFilter, callback, data, position,
            direction, distance, 0);
        position->x -= actor->scaleFactor * sphere->center.x;
        position->y -= actor->scaleFactor * sphere->center.y;
        position->z -= sphere->center.z * actor->scaleFactor;
        location.position = *position;
        if (t3dSetActorLocation(world, actor, &location)) {
            location.position = old;
            t3dSetActorLocation(world, actor, &location);
            position->x = old.x;
            result = -49858;
            position->y = old.y;
            position->z = old.z;
            *distance = 0.0f;
            direction->x = 0.0f;
            direction->y = 0.0f;
            direction->z = 0.0f;
        } else
            result = 0;
        break;
    default:
        return -49858;
    }
    return result;
}

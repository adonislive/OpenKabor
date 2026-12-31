// COMPILE_FLAGS: /O2
/* 0x10001420 s3dCollideActorWithWorld (exported): moves an actor's collision sphere from where the actor is toward end (for a sphere
   off the actor's center, end moved by that offset) and puts the actor where it stopped; when the actor cannot stand there it goes back
   where it was, and the distance and the direction are 0. With updateOrientation 1 the actor is handed on, so its orientation is updated
   from the last hit. *direction and *distance: the way on from there, along what was hit, and how far. Only the two sphere volumes, 0x2a
   and 0x2b, are supported. Gives 0, -49858 for another volume or none and when the actor went back. For a sphere off the actor's center
   only end is moved by the offset, not the start: the DLL's own mistake (s3dCollideActorWithWorldAlongUnitDirection 0x10001720 moves
   both). We found nothing in the DLL or in eqgame that gives an actor such a sphere, so it should not show in the game.
   The message for a volume of another kind is made, but never printed.
   The places are put back field by field: a struct copy ties the stores into position to one another, and the compiler then stores
   x before y in the second arm, where the DLL has y first. The last z through volume keeps the factors of the products in order. */
#include <stdio.h>
#include "Actor.h"
#include "s3dcoll.h"

int __cdecl s3dCollideSphereWithWorld(T3D_WORLD* world, CollisionContext* context, T3D_XYZ* start, T3D_XYZ* end,
    float radius, ActorFilterFunc actorFilter, CollisionCallbackFunc callback, unsigned long* data, T3D_XYZ* position, T3D_XYZ* direction,
    float* distance, struct T3D_tagACTORINSTANCE* actor);   /* 0x100019d0 */
int __cdecl t3dSetActorLocation(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_LOCATION* location);   /* 0x1000d360 */

int __cdecl s3dCollideActorWithWorld(T3D_ACTORINSTANCE* actor, T3D_WORLD* world, CollisionContext* context, T3D_XYZ* end,
    ActorFilterFunc actorFilter, CollisionCallbackFunc callback, unsigned long* data, T3D_XYZ* position, T3D_XYZ* direction,
    float* distance, int updateOrientation)   /* 0x10001420 */
{
    int result = 0;
    T3D_ACTORINSTANCE* actorToTilt = 0;
    Volume* volume;
    T3D_LOCATION location;
    T3D_XYZ old, moved;
    T3D_XYZSPHERE* sphere;
    char message[256];

    if (!actor || !(volume = actor->collisionVolume))
        return -49858;
    location = actor->location;
    if (updateOrientation == 1)
        actorToTilt = actor;
    switch (volume->type) {
    case 0x2a:   /* a sphere */
        old = location.position;
        s3dCollideSphereWithWorld(world, context, &old, end, ((Sphere*)volume)->radius * actor->scaleFactor, actorFilter, callback,
            data, position, direction, distance, (struct T3D_tagACTORINSTANCE*)actorToTilt);
        location.position = *position;
        if (t3dSetActorLocation(world, actor, &location)) {
            location.position.x = old.x;
            location.position.y = old.y;
            location.position.z = old.z;
            t3dSetActorLocation(world, actor, &location);
            position->x = old.x;
            position->y = old.y;
            position->z = old.z;
            *distance = 0.0f;
            result = -49858;
            direction->x = 0.0f;
            direction->y = 0.0f;
            direction->z = 0.0f;
        }
        break;
    case 0x2b:   /* a sphere off its origin */
        sphere = (T3D_XYZSPHERE*)volume;
        old = location.position;
        moved.x = actor->scaleFactor * sphere->center.x + end->x;
        moved.y = sphere->center.y * actor->scaleFactor + end->y;
        moved.z = sphere->center.z * actor->scaleFactor + end->z;
        s3dCollideSphereWithWorld(world, context, &old, &moved, sphere->radius * actor->scaleFactor, actorFilter, callback, data, position,
            direction, distance, (struct T3D_tagACTORINSTANCE*)actorToTilt);
        position->x -= actor->scaleFactor * sphere->center.x;
        position->y -= sphere->center.y * actor->scaleFactor;
        position->z -= ((T3D_XYZSPHERE*)volume)->center.z * actor->scaleFactor;
        location.position = *position;
        if (t3dSetActorLocation(world, actor, &location)) {
            location.position.x = old.x;
            location.position.y = old.y;
            location.position.z = old.z;
            t3dSetActorLocation(world, actor, &location);
            position->x = old.x;
            position->y = old.y;
            position->z = old.z;
            *distance = 0.0f;
            direction->x = 0.0f;
            direction->y = 0.0f;
            direction->z = 0.0f;
            result = -49858;
        }
        break;
    default:
        sprintf(message, "s3dCollideActorWithWorld: Unsupported collision type (%d) (should be %d or %d).\n", actor->collisionVolume->type, 0x2a, 0x2b);
        result = -49858;
        break;
    }
    return result;
}

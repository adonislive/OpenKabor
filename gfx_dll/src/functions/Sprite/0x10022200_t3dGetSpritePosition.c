/* 0x10022200 t3dGetSpritePosition: puts the place of an actor's sprite in the world into *location: the actor's position, moved by the
   sprite's center offset, which is turned and scaled as the actor is. Gives 0, or -49858 and the actor's position for any other type,
   such as a simple sprite (6) or a particle cloud (0x4d).
   The labels after the switch decide which copies of the center offset the compiler merges. */
#include "Sprite.h"

int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);    /* 0x10047820 */

/* Turns and moves a point; the name is ours. */
static __inline void transformPoint(T3D_XYZ* out, T3D_XYZ* in, float (*m)[3], T3D_XYZ* position)
{
    out->x = (in->x * m[0][0]) + (in->y * m[1][0]) + (in->z * m[2][0]) + position->x;
    out->y = (in->x * m[0][1]) + (in->y * m[1][1]) + (in->z * m[2][1]) + position->y;
    out->z = (in->x * m[0][2]) + (in->y * m[1][2]) + (in->z * m[2][2]) + position->z;
}

int __cdecl t3dGetSpritePosition(T3D_ACTORINSTANCE* actor, T3D_OBJECT* sprite, T3D_XYZ* location)   /* 0x10022200 */
{
    T3D_XYZ offset;
    T3D_XYZ* position = &actor->location.position;
    float scale;
    int result = 0;
    int moved;

    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        goto unmoved;
    case 0x0a:
        offset = ((Sprite2D*)sprite)->centerOffset;
        goto leave2D;
    case 0x0c:
        offset = ((Sprite3D*)sprite)->centerOffset;
        break;
    case 0x48:
        offset = ((S3D_DMSPRITEINSTANCE*)sprite)->centerOffset;
        break;
    case 0x12:
        offset = ((CompositeSprite*)sprite)->centerOffset;
        break;
    case 0x14:
        offset = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset;
        break;
    default:
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        result = -49858;
        goto leaveUnknown;
    }
leaveUnknown:
leave2D:
    moved = offset.x != 0.0f || offset.y != 0.0f || offset.z != 0.0f;
    if (moved) {
        scale = actor->scaleFactor;
        _t3dComputeObjectToWorldCoefficients(actor, scale, &actor->location);
        transformPoint(location, &offset, actor->objectToWorld, position);
    } else {
unmoved:
        *location = *position;
    }
    return result;
}

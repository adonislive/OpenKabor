// COMPILE_FLAGS: /O2
/* 0x10008350 s3dCullMovingSphereWithHSpriteBoundingBox: 1 if a moving sphere stays wholly to one side of a hierarchical sprite's
   bounding box all the way (both ends past the same face, by the radius), 0 if it may touch it. s3dCollideMovingSphereWithRegion
   0x10002480 asks it for an actor's hierarchical sprite with flag 0x400000. */
#include "Hsprite.h"
#include "s3dcoll.h"

int __cdecl s3dCullMovingSphereWithHSpriteBoundingBox(S3D_COLLSPHERE_INFO* sphere, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10008350 */
{
    float radius = sphere->radius;
    T3D_XYZ* box = sprite->definition->boundingBox;

    if (sphere->start.x - radius > box[1].x && sphere->end.x - radius > box[1].x
        || radius + sphere->start.x < box[0].x && radius + sphere->end.x < box[0].x
        || sphere->start.y - radius > box[1].y && sphere->end.y - radius > box[1].y
        || radius + sphere->start.y < box[0].y && radius + sphere->end.y < box[0].y
        || sphere->start.z - radius > box[1].z && sphere->end.z - radius > box[1].z
        || radius + sphere->start.z < box[0].z && radius + sphere->end.z < box[0].z)
        return 1;
    return 0;
}

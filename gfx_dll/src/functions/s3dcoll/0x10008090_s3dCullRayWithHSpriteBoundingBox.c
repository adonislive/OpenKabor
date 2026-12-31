// COMPILE_FLAGS: /O2
/* 0x10008090 s3dCullRayWithHSpriteBoundingBox: 1 if a ray segment stays wholly to one side of a hierarchical sprite's bounding box (both
   ends past the same face), 0 if it may cross it. s3dCollideRayWithRegion 0x10005a40 asks it with the ray in the sprite's space. */
#include "Hsprite.h"
#include "s3dcoll.h"

int __cdecl s3dCullRayWithHSpriteBoundingBox(S3D_COLLRAY_INFO* ray, T3D_HIERARCHICALSPRITEINSTANCE* sprite)   /* 0x10008090 */
{
    T3D_XYZ* box = sprite->definition->boundingBox;

    if (ray->start.x > box[1].x && ray->end.x > box[1].x
        || ray->start.x < box[0].x && ray->end.x < box[0].x
        || ray->start.y > box[1].y && ray->end.y > box[1].y
        || ray->start.y < box[0].y && ray->end.y < box[0].y
        || ray->start.z > box[1].z && ray->end.z > box[1].z
        || ray->start.z < box[0].z && ray->end.z < box[0].z)
        return 1;
    return 0;
}

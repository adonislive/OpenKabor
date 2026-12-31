// COMPILE_FLAGS: /O2
/* 0x10007ee0 s3dCullRayWithDMSpriteBoundingBox (named as in the PPC client, isRayOutsideDMSpriteBoundingBox here before):
   1 if a ray segment stays wholly to one side of a DM sprite's bounding box (both ends past the same face), 0 if it may cross it;
   the box of the definition's data, whichever of the two kinds it was made with. s3dCollideRayWithRegion 0x10005a40 asks it with the
   ray in the sprite's space. */
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dCullRayWithDMSpriteBoundingBox(S3D_COLLRAY_INFO* ray, S3D_DMSPRITEINSTANCE* sprite)   /* 0x10007ee0 */
{
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;

    if (definition->data) {
        DMSpriteData* data = definition->data;

        if (ray->start.x > data->boundingBoxMax.x && ray->end.x > data->boundingBoxMax.x
            || ray->start.x < data->boundingBoxMin.x && ray->end.x < data->boundingBoxMin.x
            || ray->start.y > data->boundingBoxMax.y && ray->end.y > data->boundingBoxMax.y
            || ray->start.y < data->boundingBoxMin.y && ray->end.y < data->boundingBoxMin.y
            || ray->start.z > data->boundingBoxMax.z && ray->end.z > data->boundingBoxMax.z
            || ray->start.z < data->boundingBoxMin.z && ray->end.z < data->boundingBoxMin.z)
            return 1;
        return 0;
    } else {
        DMSpriteData2* data = definition->data2;

        if (ray->start.x > data->boundingBoxMax.x && ray->end.x > data->boundingBoxMax.x
            || ray->start.x < data->boundingBoxMin.x && ray->end.x < data->boundingBoxMin.x
            || ray->start.y > data->boundingBoxMax.y && ray->end.y > data->boundingBoxMax.y
            || ray->start.y < data->boundingBoxMin.y && ray->end.y < data->boundingBoxMin.y
            || ray->start.z > data->boundingBoxMax.z && ray->end.z > data->boundingBoxMax.z
            || ray->start.z < data->boundingBoxMin.z && ray->end.z < data->boundingBoxMin.z)
            return 1;
    }
    return 0;
}

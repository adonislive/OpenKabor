// COMPILE_FLAGS: /O2
/* 0x10008140 s3dCullMovingSphereWithDMSpriteBoundingBox: 1 if a moving sphere stays wholly to one side of a DM sprite's bounding box
   all the way (both ends past the same face, by the radius), 0 if it may touch it; the box of the definition's data, whichever of the two
   kinds it was made with. s3dCollideMovingSphereWithRegion 0x10002480 asks it for an actor's DM sprite. */
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dCullMovingSphereWithDMSpriteBoundingBox(S3D_COLLSPHERE_INFO* sphere, S3D_DMSPRITEINSTANCE* sprite)   /* 0x10008140 */
{
    float radius = sphere->radius;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;

    if (definition->data) {
        DMSpriteData* data = definition->data;

        if (sphere->start.x - radius > data->boundingBoxMax.x && sphere->end.x - radius > data->boundingBoxMax.x
            || radius + sphere->start.x < data->boundingBoxMin.x && radius + sphere->end.x < data->boundingBoxMin.x
            || sphere->start.y - radius > data->boundingBoxMax.y && sphere->end.y - radius > data->boundingBoxMax.y
            || radius + sphere->start.y < data->boundingBoxMin.y && radius + sphere->end.y < data->boundingBoxMin.y
            || sphere->start.z - radius > data->boundingBoxMax.z && sphere->end.z - radius > data->boundingBoxMax.z
            || radius + sphere->start.z < data->boundingBoxMin.z && radius + sphere->end.z < data->boundingBoxMin.z)
            return 1;
        return 0;
    } else {
        DMSpriteData2* data = definition->data2;

        if (sphere->start.x - radius > data->boundingBoxMax.x && sphere->end.x - radius > data->boundingBoxMax.x
            || radius + sphere->start.x < data->boundingBoxMin.x && radius + sphere->end.x < data->boundingBoxMin.x
            || sphere->start.y - radius > data->boundingBoxMax.y && sphere->end.y - radius > data->boundingBoxMax.y
            || radius + sphere->start.y < data->boundingBoxMin.y && radius + sphere->end.y < data->boundingBoxMin.y
            || sphere->start.z - radius > data->boundingBoxMax.z && sphere->end.z - radius > data->boundingBoxMax.z
            || radius + sphere->start.z < data->boundingBoxMin.z && radius + sphere->end.z < data->boundingBoxMin.z)
            return 1;
    }
    return 0;
}

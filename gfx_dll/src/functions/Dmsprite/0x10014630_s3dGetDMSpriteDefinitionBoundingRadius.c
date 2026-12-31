/* 0x10014630 s3dGetDMSpriteDefinitionBoundingRadius: the bounding radius a mesh definition was made with. */
#include "Dmsprite.h"

float __cdecl s3dGetDMSpriteDefinitionBoundingRadius(S3D_DMSPRITEDEFINITION* definition)   /* 0x10014630 */
{
    if (definition->data)
        return definition->data->boundingRadius;
    return definition->data2->boundingRadius;
}

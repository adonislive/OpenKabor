/* 0x10014610 s3dGetDMSpriteDefinitionNumFaces: how many faces a mesh definition has. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMSpriteDefinitionNumFaces(S3D_DMSPRITEDEFINITION* definition)   /* 0x10014610 */
{
    if (definition->data)
        return definition->data->numFaces;
    return definition->data2->numFaces;
}

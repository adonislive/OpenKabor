/* 0x100145b0 s3dGetDMSpriteDefinitionNumUVs: how many UVs (places in the texture) a mesh definition has. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMSpriteDefinitionNumUVs(S3D_DMSPRITEDEFINITION* definition)   /* 0x100145b0 */
{
    if (definition->data)
        return definition->data->numUVs;
    return definition->data2->numUVs;
}

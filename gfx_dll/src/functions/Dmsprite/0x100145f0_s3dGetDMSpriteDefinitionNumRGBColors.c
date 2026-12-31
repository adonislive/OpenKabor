/* 0x100145f0 s3dGetDMSpriteDefinitionNumRGBColors: how many point colors a mesh definition has. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMSpriteDefinitionNumRGBColors(S3D_DMSPRITEDEFINITION* definition)   /* 0x100145f0 */
{
    if (definition->data)
        return definition->data->numRGBColors;
    return definition->data2->numRGBColors;
}

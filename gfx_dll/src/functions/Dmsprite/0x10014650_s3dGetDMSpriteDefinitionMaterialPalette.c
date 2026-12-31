/* 0x10014650 s3dGetDMSpriteDefinitionMaterialPalette: the material palette of a mesh definition, or 0. */
#include "Dmsprite.h"

struct S3D_MATERIALPALETTE* __cdecl s3dGetDMSpriteDefinitionMaterialPalette(S3D_DMSPRITEDEFINITION* definition)   /* 0x10014650 */
{
    if (definition->data)
        return definition->data->materialPalette;
    return definition->data2->materialPalette;
}

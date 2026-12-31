/* 0x10014590 s3dGetDMSpriteDefinitionNumVertices: how many points a mesh definition has. The DLL exports the same code as
   s3dGetDMTrackDefinitionNumDeformationsPerFrame too. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMSpriteDefinitionNumVertices(S3D_DMSPRITEDEFINITION* definition)   /* 0x10014590 */
{
    if (definition->data)
        return definition->data->numVertices;
    return definition->data2->numVertices;
}

/* 0x100145d0 s3dGetDMSpriteDefinitionNumVertexNormals: how many point normals a mesh definition has. */
#include "Dmsprite.h"

unsigned int __cdecl s3dGetDMSpriteDefinitionNumVertexNormals(S3D_DMSPRITEDEFINITION* definition)   /* 0x100145d0 */
{
    if (definition->data)
        return definition->data->numVertexNormals;
    return definition->data2->numVertexNormals;
}

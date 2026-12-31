/* 0x1000a110 t3dGet3DSpriteDefinitionVertexList: copies all vertices of a 3D sprite definition to `vertices`, which must have room for them
   (t3dGet3DSpriteDefinitionNumVertices 0x1000af50). Gives 0. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionVertexList(Sprite3DDefinition* definition, T3D_XYZ* vertices)   /* 0x1000a110 */
{
    memcpy(vertices, definition->vertices, definition->numVertices * sizeof(T3D_XYZ));
    return 0;
}

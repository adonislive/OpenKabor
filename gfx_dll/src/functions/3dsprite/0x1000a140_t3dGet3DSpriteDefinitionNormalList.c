/* 0x1000a140 t3dGet3DSpriteDefinitionNormalList: copies the normals of a 3D sprite definition, one for each vertex, to `normals`, which must
   have room for them. Gives 0, or -49858 when it was defined without normals. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionNormalList(Sprite3DDefinition* definition, T3D_XYZ* normals)   /* 0x1000a140 */
{
    int result = 0;

    if (!definition->normals)
        result = -49858;
    else
        memcpy(normals, definition->normals, definition->numVertices * sizeof(T3D_XYZ));
    return result;
}

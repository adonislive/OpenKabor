/* 0x1000ae40 t3dSet3DSpritePolygonUVList: sets u and v for each vertex of one polygon (from 0) of a 3D sprite, two floats a vertex. They are
   copied into the list that the polygon has. Gives 0, or -49858 when there is no such polygon. The DLL's own mistake: it doesn't test
   whether the polygon has such a list; without one (0) it writes at address 0. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonUVList(Sprite3D* sprite, unsigned int index, float* uvs)   /* 0x1000ae40 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        memcpy(sprite->renderInfo[index].uvList, uvs, sprite->definition->polygons[index].numVertices * 2 * sizeof(float));
    return result;
}

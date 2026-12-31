/* 0x1000ade0 t3dGet3DSpritePolygonUVList: copies u and v for each vertex of one polygon (from 0) of a 3D sprite to `uvs`, two floats a vertex.
   Gives 0, or -49858 when there is no such polygon. The DLL's own mistake: it doesn't test whether the polygon has such a list; without
   one (0) it reads at address 0. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpritePolygonUVList(Sprite3D* sprite, unsigned int index, float* uvs)   /* 0x1000ade0 */
{
    T3D_RENDERINFO* infos;
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else {
        infos = sprite->renderInfo;
        if (!infos)
            infos = sprite->definition->defaultInstance->renderInfo;
        memcpy(uvs, infos[index].uvList, sprite->definition->polygons[index].numVertices * 2 * sizeof(float));
    }
    return result;
}

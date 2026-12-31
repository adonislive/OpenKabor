/* 0x1000a1f0 t3dGet3DSpriteDefinitionPolygonVertexList: copies the vertices of one polygon (from 0) of a 3D sprite definition to `vertices`.
   Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionPolygonVertexList(Sprite3DDefinition* definition, unsigned int index,
    T3D_XYZ* vertices)   /* 0x1000a1f0 */
{
    T3D_POLYGON* face;
    unsigned int* number;
    T3D_XYZ* end;
    T3D_XYZ* all;
    int result = 0;

    if (index >= definition->numPolygons)
        result = -49858;
    else {
        face = &definition->polygons[index];
        all = definition->vertices;
        number = face->vertexIndexList;
        for (end = vertices + face->numVertices; vertices < end; vertices++)
            *vertices = all[*number++];
    }
    return result;
}

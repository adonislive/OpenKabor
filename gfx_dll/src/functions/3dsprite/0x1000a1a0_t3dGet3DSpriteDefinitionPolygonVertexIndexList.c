/* 0x1000a1a0 t3dGet3DSpriteDefinitionPolygonVertexIndexList: copies the numbers of the vertices of one polygon (from 0) of a 3D sprite
   definition to `list`. Each is a place, from 0, in the definition's vertices. Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionPolygonVertexIndexList(Sprite3DDefinition* definition, unsigned int index,
    unsigned int* list)   /* 0x1000a1a0 */
{
    T3D_POLYGON* face;
    int result = 0;

    if (index >= definition->numPolygons)
        result = -49858;
    else {
        face = &definition->polygons[index];
        memcpy(list, face->vertexIndexList, face->numVertices * sizeof(unsigned int));
    }
    return result;
}

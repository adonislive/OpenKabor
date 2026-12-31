/* 0x1000a180 t3dGet3DSpriteDefinitionPolygonNumVertices: how many vertices one polygon (from 0) of a 3D sprite definition has; 0 when there is
   no such polygon. */
#include "3dsprite.h"

unsigned int __cdecl t3dGet3DSpriteDefinitionPolygonNumVertices(Sprite3DDefinition* definition, unsigned int index)   /* 0x1000a180 */
{
    if (index >= definition->numPolygons)
        return 0;
    return definition->polygons[index].numVertices;
}

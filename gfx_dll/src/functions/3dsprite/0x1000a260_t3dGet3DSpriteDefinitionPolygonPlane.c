/* 0x1000a260 t3dGet3DSpriteDefinitionPolygonPlane: makes `plane` a plane (type 0x2f) with the normal and the distance of one polygon (from 0)
   of a 3D sprite definition. Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteDefinitionPolygonPlane(Sprite3DDefinition* definition, unsigned int index, Plane* plane)   /* 0x1000a260 */
{
    T3D_PLANAREQUATION* source;
    int result = 0;

    if (index >= definition->numPolygons)
        result = -49858;
    else {
        source = &definition->polygons[index].plane;
        plane->type = 0x2f;
        plane->normal = source->normal;
        plane->distance = source->distance;
    }
    return result;
}

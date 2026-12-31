/* 0x1000acb0 t3dSet3DSpritePolygonUAxis: sets the u axis of one polygon (from 0) of a 3D sprite: by its name the direction in which the
   texture's u grows (nothing in the DLL works with a 3D sprite's). Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonUAxis(Sprite3D* sprite, unsigned int index, T3D_XYZ* axis)   /* 0x1000acb0 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].uAxis = *axis;
    return result;
}

/* 0x1000ad70 t3dSet3DSpritePolygonVAxis: sets the v axis of one polygon (from 0) of a 3D sprite: by its name the direction in which the
   texture's v grows (nothing in the DLL works with it). Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonVAxis(Sprite3D* sprite, unsigned int index, T3D_XYZ* axis)   /* 0x1000ad70 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].vAxis = *axis;
    return result;
}

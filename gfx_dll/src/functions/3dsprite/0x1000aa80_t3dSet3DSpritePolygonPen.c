/* 0x1000aa80 t3dSet3DSpritePolygonPen: sets the pen of one polygon (from 0) of a 3D sprite, the number of a color in a palette. Gives 0, or
   -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonPen(Sprite3D* sprite, unsigned int index, unsigned char pen)   /* 0x1000aa80 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].pen = pen;
    return result;
}

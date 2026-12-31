/* 0x1000aef0 t3dSet3DSpritePolygonTwoSided: sets whether one polygon (from 0) of a 3D sprite can be seen from behind too (not 0). Gives 0, or
   -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonTwoSided(Sprite3D* sprite, unsigned int index, int twoSided)   /* 0x1000aef0 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].twoSided = twoSided;
    return result;
}

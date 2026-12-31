/* 0x1000a9f0 t3dSet3DSpritePolygonAmbientScaler: sets the ambient scaler of one polygon (from 0) of a 3D sprite: how much of the ambient light
   it takes (1: all of it), when its render method uses that light. Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonAmbientScaler(Sprite3D* sprite, unsigned int index, float scaler)   /* 0x1000a9f0 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].ambientScaler = scaler;
    return result;
}

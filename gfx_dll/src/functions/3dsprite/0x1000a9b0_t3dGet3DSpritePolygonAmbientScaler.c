/* 0x1000a9b0 t3dGet3DSpritePolygonAmbientScaler: the ambient scaler of one polygon (from 0) of a 3D sprite: how much of the ambient light it
   takes (1: all of it), when its render method uses that light; 0 when there is no such polygon. */
#include "3dsprite.h"

float __cdecl t3dGet3DSpritePolygonAmbientScaler(Sprite3D* sprite, unsigned int index)   /* 0x1000a9b0 */
{
    T3D_RENDERINFO* infos;

    if (index >= sprite->definition->numPolygons)
        return 0.0f;
    infos = sprite->renderInfo;
    if (!infos)
        infos = sprite->definition->defaultInstance->renderInfo;
    return infos[index].ambientScaler;
}

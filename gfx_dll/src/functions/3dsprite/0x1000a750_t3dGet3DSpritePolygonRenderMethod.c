/* 0x1000a750 t3dGet3DSpritePolygonRenderMethod: the render method of one polygon (from 0) of a 3D sprite (the numbers:
   t3dSet3DSpritePolygonRenderMethod 0x1000a780); 0 when there is no such polygon. */
#include "3dsprite.h"

unsigned int __cdecl t3dGet3DSpritePolygonRenderMethod(Sprite3D* sprite, unsigned int index)   /* 0x1000a750 */
{
    T3D_RENDERINFO* infos;

    if (index >= sprite->definition->numPolygons)
        return 0;
    infos = sprite->renderInfo;
    if (!infos)
        infos = sprite->definition->defaultInstance->renderInfo;
    return infos[index].renderMethod;
}

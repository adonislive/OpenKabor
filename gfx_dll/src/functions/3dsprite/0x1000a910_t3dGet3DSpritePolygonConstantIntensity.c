/* 0x1000a910 t3dGet3DSpritePolygonConstantIntensity: the constant intensity of one polygon (from 0) of a 3D sprite: how bright it is, from 0
   to 1, when its render method lights it evenly; 0 when there is no such polygon. */
#include "3dsprite.h"

float __cdecl t3dGet3DSpritePolygonConstantIntensity(Sprite3D* sprite, unsigned int index)   /* 0x1000a910 */
{
    T3D_RENDERINFO* infos;

    if (index >= sprite->definition->numPolygons)
        return 0.0f;
    infos = sprite->renderInfo;
    if (!infos)
        infos = sprite->definition->defaultInstance->renderInfo;
    return infos[index].constantIntensity;
}

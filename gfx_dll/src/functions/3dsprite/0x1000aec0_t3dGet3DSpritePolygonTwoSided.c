/* 0x1000aec0 t3dGet3DSpritePolygonTwoSided: whether one polygon (from 0) of a 3D sprite can be seen from behind too (not 0); 0 when there is no
   such polygon. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpritePolygonTwoSided(Sprite3D* sprite, unsigned int index)   /* 0x1000aec0 */
{
    T3D_RENDERINFO* infos;

    if (index >= sprite->definition->numPolygons)
        return 0;
    infos = sprite->renderInfo;
    if (!infos)
        infos = sprite->definition->defaultInstance->renderInfo;
    return infos[index].twoSided;
}

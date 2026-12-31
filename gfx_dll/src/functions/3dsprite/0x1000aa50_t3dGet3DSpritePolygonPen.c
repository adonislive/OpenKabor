/* 0x1000aa50 t3dGet3DSpritePolygonPen: the pen of one polygon (from 0) of a 3D sprite, the number of a color in a palette; 0 when there is no
   such polygon. */
#include "3dsprite.h"

unsigned char __cdecl t3dGet3DSpritePolygonPen(Sprite3D* sprite, unsigned int index)   /* 0x1000aa50 */
{
    T3D_RENDERINFO* infos;

    if (index >= sprite->definition->numPolygons)
        return 0;
    infos = sprite->renderInfo;
    if (!infos)
        infos = sprite->definition->defaultInstance->renderInfo;
    return infos[index].pen;
}

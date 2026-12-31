/* 0x1000ad20 t3dGet3DSpritePolygonVAxis: copies the v axis of one polygon (from 0) of a 3D sprite to `axis`: by its name the direction in which
   the texture's v grows (nothing in the DLL works with it). Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpritePolygonVAxis(Sprite3D* sprite, unsigned int index, T3D_XYZ* axis)   /* 0x1000ad20 */
{
    T3D_RENDERINFO* infos;
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else {
        infos = sprite->renderInfo;
        if (!infos)
            infos = sprite->definition->defaultInstance->renderInfo;
        *axis = infos[index].vAxis;
    }
    return result;
}

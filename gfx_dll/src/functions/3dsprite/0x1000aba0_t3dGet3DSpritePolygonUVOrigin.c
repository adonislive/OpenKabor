/* 0x1000aba0 t3dGet3DSpritePolygonUVOrigin: copies the u and v origin of one polygon (from 0) of a 3D sprite to `origin`: by its name the point
   where the texture starts (nothing in the DLL works with it). Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpritePolygonUVOrigin(Sprite3D* sprite, unsigned int index, T3D_XYZ* origin)   /* 0x1000aba0 */
{
    T3D_RENDERINFO* infos;
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else {
        infos = sprite->renderInfo;
        if (!infos)
            infos = sprite->definition->defaultInstance->renderInfo;
        *origin = infos[index].uvOrigin;
    }
    return result;
}

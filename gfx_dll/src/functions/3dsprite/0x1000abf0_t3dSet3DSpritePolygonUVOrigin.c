/* 0x1000abf0 t3dSet3DSpritePolygonUVOrigin: sets the u and v origin of one polygon (from 0) of a 3D sprite: by its name the point where the
   texture starts (nothing in the DLL works with it). Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonUVOrigin(Sprite3D* sprite, unsigned int index, T3D_XYZ* origin)   /* 0x1000abf0 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].uvOrigin = *origin;
    return result;
}
